/* SPDX-License-Identifier: GPL-3.0-only
 * RAVE-1 performance controller. UI thread only. Clock follows audio sixteenths.
 */
typedef struct {
    const char *name;
    int bpm,kit,bass,gate,pad,wave,energy,acid,melody;
} RaveStyle;
static const RaveStyle styles[] = {
    {"HYPNOTIC",132,0,1,3,7,1,49,32,20},
    {"DEEP TECHNO",134,5,9,0,5,1,45,24,38},
    {"HARDGROOVE",138,2,4,2,6,3,73,30,17},
    {"ACID TECHNO",142,3,2,2,13,0,68,67,22},
    {"ACID TRANCE",145,2,3,1,9,0,71,58,66},
    {"PSY TRANCE",146,3,9,1,11,5,74,45,48},
    {"HARD TRANCE",150,6,11,0,9,2,85,42,82},
    {"INDUSTRIAL",150,6,13,3,10,6,89,62,12},
    {"HARD TECHNO",155,6,2,1,14,2,96,55,18}
};
typedef struct {
    int form,style,macro[4],bar,length,track,mode,target,ramp,remaining,origin;
    int undoAcid,next,variant,undoWave,undoGate,undoLen,gate,manual,dir,locks;
    uint32_t last,seed;
} Rave;
static Rave rv;
static const char *const modes[]={"AUTO","JAM","LIVE"};
static int limit100(int v){return v<0?0:v>100?100:v;}
static unsigned dice(void){
    rv.seed=1664525u*rv.seed+1013904223u;
    return rv.seed>>8;
}
static void param(int p,int v){
    v=clamp_par(p,v);
    if(proj.par[p]!=v){proj.par[p]=(int16_t)v;en_set(p,v);}
}
static void macros(int group){
    int e=rv.macro[0],a=rv.macro[1],m=rv.macro[2],v=rv.macro[3];
    if(group<0||group==0){
        param(P_PULSE,48+e/3);param(P_DRIVE,10+e*3/5);
        param(P_BASS,28+e/2-a/8);param(P_DR_CUT,16+e/2);
        param(P_LANE+9,e);param(P_LANE+12,limit100(2*e-55));
        param(P_LANE+15,limit100(2*e-64));
        rave_rumble=e;
    }
    if((group<0&&!(rv.locks&4))||group==1){
        param(P_ACID,a*4/5);param(P_AC_CUT,12+a*3/4);
        param(P_AC_RES,38+a/2);param(P_AC_ACC,20+a*3/4);
        param(P_AC_DENS,28+a/2);
    }
    if((group<0&&!(rv.locks&8))||group==2){
        param(P_PAD,m*3/4);param(P_BRIGHT,22+m*2/3);
        param(P_DETUNE,10+m/2);param(P_REVERB,15+m/4);
    }
    if(group<0||group==3){
        param(P_EVOLVE,v);param(P_MOTION,v);param(P_DRIFT,v/2);
        param(P_AC_MUT,v/2);param(P_DD_CHANGE,v?2:0);
        param(P_DD_EVERY,v>75?1:v>45?2:3);param(P_DD_MUTATE,v>55?2:0);
    }
}
static void target(int bpm){
    rv.target=clamp_par(P_TEMPO,bpm);
    rv.origin=proj.par[P_TEMPO];rv.remaining=rv.ramp*16;
    if(!rv.remaining||!en_playing){param(P_TEMPO,rv.target);rv.remaining=0;}
}
static void track_start(int style,int first){
    const RaveStyle *s=&styles[style];
    rv.undoWave=-1;rv.style=style;rv.track++;rv.bar=0;rv.next=0;
    rv.form=dice()%3;rv.length=160+32*(int)(dice()%4);
    if(first||rv.mode==0||style!=rv.manual){
        rv.macro[0]=s->energy;rv.macro[1]=s->acid;rv.macro[2]=s->melody;
    }
    rv.manual=style;
    if(first||(rv.mode==0&&rv.target!=s->bpm))target(s->bpm);
    if(!(rv.locks&1)){
        param(P_KIT_KICK,s->kit);param(P_KIT_HAT,s->kit);
        param(P_KIT_SNARE,s->kit);param(P_KIT_PERC,dice()%8);
        param(P_PATTERN,dice()%EN_NPAT);
        for(int i=0;i<EN_NPAT;i++)en_pats[i][0]=0x1111;
    }
    if(!(rv.locks&2)){param(P_DR_INST,s->bass);rv.gate=rave_gate=s->gate;}
    if(!(rv.locks&4)){if(!first)rave_motif=1;param(P_AC_WAVE,s->wave);param(P_AC_LEN,16);param(P_AC_SLIDE,25+dice()%45);}
    if(!(rv.locks&8))param(P_PADTONE,s->pad);
    param(P_ECHO,24);param(P_LINKS,0);macros(-1);
    en_section(EN_CMD_DROP);
}
static void rave_init(uint32_t seed){
    memset(&rv,0,sizeof rv);rv.seed=seed;rv.dir=1;rv.mode=1;
    rv.ramp=16;rv.macro[3]=48;rv.undoWave=-1;
    rave_mute=rave_locks=rave_motif=0;rv.last=0;
    param(P_ROOT,5);param(P_MODE,MODE_AEOLIAN);
    proj.pool=EN_MODE_POOL[MODE_AEOLIAN];en_pool(proj.pool);
    /* Set the noise floor once. The squared gain curve makes even small outro boosts conspicuous. */
    param(P_NOISE,9);
    track_start(3,1);rv.remaining=0;param(P_TEMPO,142);
}
static void variation(int what){
    rave_motif=(what&1)&&!(rv.locks&4)?1:0;
    rv.undoAcid=rave_motif;rv.undoWave=proj.par[P_AC_WAVE];rv.undoGate=rv.gate;rv.undoLen=proj.par[P_AC_LEN];
    if((what&1)&&!(rv.locks&4)){
        param(P_AC_WAVE,(rv.undoWave+1+dice()%6)%8);
        param(P_AC_LEN,8+dice()%9);
    }
    if((what&2)&&!(rv.locks&2))rv.gate=rave_gate=(rv.gate+1+dice()%3)%4;
}
static void rave_tick(void){
    uint32_t n=en_bars;
    if(!en_playing){rv.last=0;return;}
    if(n==rv.last)return;
    rv.last=n;
    if(rv.remaining&&!en_ext){
        int total=rv.ramp*16;
        --rv.remaining;
        param(P_TEMPO,rv.target+(rv.origin-rv.target)*rv.remaining/total);
    }
    /* Queue structural changes during step 16, before the next downbeat. */
    if(!n||(n&15u))return;
    if(rv.variant){variation(rv.variant);rv.variant=0;}
    if(rv.next){track_start(rv.next-1,0);return;}
    if(en_frozen||!rv.macro[3]||rv.mode==2)return;
    int b=++rv.bar;
    if(b>=rv.length){
        int s=rv.style;
        if(!rv.mode){
            if(s==8)rv.dir=-1;
            if(!s)rv.dir=1;
            s+=rv.dir;
        }
        track_start(s,0);return;
    }
    if(b==16)macros(-1);
    if(b==32&&!(rv.locks&4))param(P_AC_CUT,24+rv.macro[1]*2/3);
    if(b==48&&!(rv.locks&8))param(P_PAD,rv.macro[2]*4/5);
    if(b==rv.length-24&&!rv.mode){
        int next=rv.style==8?7:rv.style==0?1:rv.style+rv.dir;
        target(styles[next].bpm);
        if(!(rv.locks&1))param(P_KIT_HAT,styles[next].kit);
    }
    if(b==80&&rv.track%3==0&&!(rv.locks&4))rave_motif=3;
    if(!(b%32)&&dice()%100u<(unsigned)rv.macro[3])variation(3);
    if((b==64&&rv.form==2)||(b==rv.length-48&&rv.form))en_section(EN_CMD_BREAK);
    if((b==72&&rv.form==2)||(b==rv.length-36&&rv.form))en_section(EN_CMD_BUILD);
    if(b==76||b==rv.length-32) param(P_DRIVE,25+rv.macro[0]/2);
    if(b==rv.length-16){if(!(rv.locks&8))param(P_PAD,rv.macro[2]/4);param(P_ECHO,45);}
    if(b==rv.length-8){if(!(rv.locks&4))param(P_ACID,rv.macro[1]/4);if(!(rv.locks&2))param(P_BASS,22);}
}
