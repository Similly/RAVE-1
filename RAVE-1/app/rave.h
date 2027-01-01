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
    int transition,active,phase,dest,mix_bars;
    uint32_t last,seed,turned;
    int browsing,staging,key_age,key_policy,key_span;
} Rave;
static Rave rv;
static const char *const transitions[]={"MIX","BREAK","CUT"};
static void cue_track(int style,int browsing){
    rv.next=style+1;
    rv.browsing=browsing;
    rv.turned=plat_ms();
}
static const char *const modes[]={"AUTO","JAM","LIVE"};
static void apply_output(void){
    en_output(PREF(S_MASTER),PREF(S_RUMBLE),PREF(S_DUCK),PREF(S_LIMIT));
}
static int auto_tempo(int bpm){
    return bpm<PREF(S_LOW)?PREF(S_LOW):bpm>PREF(S_HIGH)?PREF(S_HIGH):bpm;
}
static int auto_style(int current,int commit){
    int dir=rv.dir;
    for(int i=0;i<16;i++){
        if(current==8)dir=-1;
        if(!current)dir=1;
        current+=dir;
        if(PREF(S_ALLOW+current)){
            if(commit)rv.dir=dir;
            return current;
        }
    }
    return PREF(S_STYLE);
}
static int limit100(int v){return v<0?0:v>100?100:v;}
static unsigned dice(void){
    rv.seed=1664525u*rv.seed+1013904223u;
    return rv.seed>>8;
}
#include "director.h"
static void param(int p,int v){
    v=clamp_par(p,v);
    if(proj.par[p]==v)return;
    proj.par[p]=(int16_t)v;
    if(rv.staging)en_bar_set(p,v);
    else en_set(p,v);
}
#include "composer.h"
static void macros(int group){
    int e=rv.macro[0],a=rv.macro[1],m=rv.macro[2],v=rv.macro[3];
    if(group<0||group==0){
        param(P_PULSE,48+e/3);param(P_DRIVE,10+e*3/5+PREF(S_DRIVE)-50);
        param(P_BASS,28+e/2-a/8);param(P_DR_CUT,16+e/2);
        param(P_LANE+9,e);param(P_LANE+12,limit100(2*e-55));
        param(P_LANE+15,limit100(2*e-64));
        if(!rv.staging)rave_rumble=e;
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
/* Adjacent positions on the circle of fifths keep the same scale type.
 * Keep movement independent of the pattern generator's random stream. */
static void move_key(void){
    int policy=PREF(S_KEY_AUTO+rv.mode);
    if(rv.key_policy!=policy){rv.key_age=0;rv.key_policy=policy;}
    if(!policy)return;
    unsigned roll=rv.seed>>8;
    if(policy==1){
        if(!rv.key_age)rv.key_span=3+roll%3;
        if(++rv.key_age<rv.key_span)return;
        rv.key_age=0;
    }
    int step=(roll&8)?7:5;
    if(!rv.mode&&setplan.planned&&setplan.next.step)step=setplan.next.step;
    if(policy==3 && rv.staging && rv.active==RAVE_BREAK)
        step=(roll&8)?3:9;
    param(P_ROOT,(proj.par[P_ROOT]+step)%12);
}
static void track_start(int style,int first){
    const RaveStyle *s=&styles[style];
    Director *d=&setplan;
    if(!first)remember_track();
    if(rv.mode||!d->planned||style!=d->next.style)d->planned=0;
    rv.undoWave=-1;rv.style=style;rv.track++;rv.bar=0;
    rv.staging=!first&&en_playing;
    if(!first)move_key();
    rv.form=dice()%3;rv.length=160+32*(int)(dice()%4);
    if(PREF(S_LENGTH))rv.length=128+32*PREF(S_LENGTH);
    if(PREF(S_BREAKS))rv.form=PREF(S_BREAKS)-1;
    if(first||rv.mode==0||style!=rv.manual){
        rv.macro[0]=s->energy;rv.macro[1]=s->acid;rv.macro[2]=s->melody;
    }
    arrange();
    if(!rv.mode){
        if(d->planned)rv.macro[0]=d->next.energy;
        if(PREF(S_CURVE)==1)rv.macro[0]=58;
        if(PREF(S_CURVE)==2)rv.macro[0]=limit100(40+6*rv.style);
        if(PREF(S_CURVE)==3)rv.macro[0]=(rv.track&1)?55:85;
    }
    d->planned=0;
    rv.manual=style;
    if(!first&&!rv.mode&&rv.target!=auto_tempo(s->bpm))target(auto_tempo(s->bpm));
    if(!(rv.locks&1)){
        param(P_KIT_KICK,s->kit);param(P_KIT_HAT,s->kit);
        param(P_KIT_SNARE,s->kit);param(P_KIT_PERC,dice()%8);
        param(P_PATTERN,dice()%EN_NPAT);

    }
    if(!(rv.locks&2)){param(P_DR_INST,s->bass);rv.gate=s->gate;}
    if(!(rv.locks&4)){param(P_AC_WAVE,s->wave);param(P_AC_LEN,16);param(P_AC_SLIDE,25+dice()%45);}
    if(!(rv.locks&8))param(P_PADTONE,s->pad);
    param(P_ECHO,24);param(P_LINKS,0);macros(-1);
    compose(style);
    en_swap(rv.macro[0],!(rv.locks&4));
    rv.staging=0;
    en_section(EN_CMD_DROP);
}
static void rave_init(uint32_t seed){
    memset(&setplan,0,sizeof setplan);setplan.random=seed^0x823abc91u;
    en_duration(minutes[PREF(S_DURATION)]);
    memset(&rv,0,sizeof rv);rv.seed=seed;rv.dir=1;rv.mode=PREF(S_MODE);
    rv.transition=PREF(S_TRANS);rv.ramp=ramps[PREF(S_RAMP)];rv.macro[3]=PREF(S_EVOLVE);rv.undoWave=-1;
    rave_mute=rave_locks=rave_motif=0;rv.last=0;
    apply_output();
    param(P_ROOT,PREF(S_ROOT));param(P_MODE,PREF(S_SCALE));
    proj.pool=EN_MODE_POOL[PREF(S_SCALE)];en_pool(proj.pool);
    /* Set the noise floor once. The squared gain curve makes even small outro boosts conspicuous. */
    param(P_NOISE,9);
    int style=PREF(S_STYLE);
    if(!rv.mode&&!PREF(S_ALLOW+style))style=auto_style(style,1);
    track_start(style,1);
    target(rv.mode?PREF(S_TEMPO):auto_tempo(PREF(S_TEMPO)));
    en_freeze(!rv.macro[3]);
}
static void variation(int what){
    rave_motif=(what&1)&&!(rv.locks&4)?1:0;
    rv.undoAcid=rave_motif;rv.undoWave=proj.par[P_AC_WAVE];rv.undoGate=rv.gate;rv.undoLen=proj.par[P_AC_LEN];
    if((what&1)&&!(rv.locks&4)){
        param(P_AC_WAVE,(rv.undoWave+1+dice()%6)%8);
        param(P_AC_LEN,8+dice()%9);
    }
    if((what&2)&&!(rv.locks&2)){
        int beat=dice()%4;
        if(rv.style!=5)rv.gate^=1u<<(beat*4+1+dice()%3);
        else rv.gate^=4u<<(beat*4);
        rave_gate=rv.gate;
    }
}
/* Schedule on the last sixteenth before a bar line.
 * phase counts bars of the active transition. Further requests wait in next. */
static void begin_transition(int style){
    rv.active=rv.transition;
    rv.dest=style;
    rv.variant=0;
    rv.mix_bars=4<<PREF(S_MIX);
    en_transition(rv.active,rv.mix_bars);
    if(rv.active==RAVE_CUT){track_start(style,0);return;}
    rv.phase=1;
    if(rv.active==RAVE_BREAK)en_section(EN_CMD_BREAK);
    else if(en_sec!=EN_SEC_GROOVE||en_sec_req)en_section(EN_CMD_DROP);
}
static void rave_tick(void){
    uint32_t n=en_bars;

    en_scene=rv.mode==2?GROOVE:setplan.stage;
    if(en_finished){rv.phase=rv.next=0;rv.last=0;return;}
    if(en_outro&&!rv.phase){
        rv.next=0;
        setplan.stage=OUTRO;
        return;
    }
    if(!en_playing){
        rv.last=0;rv.phase=0;rv.next=0;rv.browsing=0;return;
    }
    if(n==rv.last)return;
    rv.last=n;
    if(rv.remaining&&!en_ext){
        int total=rv.ramp*16;
        --rv.remaining;
        param(P_TEMPO,rv.target+(rv.origin-rv.target)*rv.remaining/total);
    }
    /* Queue structural changes during step 16, before the next downbeat. */
    if(!n||(n&15u))return;
    if(rv.phase){
        int swap=rv.active==RAVE_MIX?rv.mix_bars/2+1:6;
        ++rv.phase;
        if(rv.phase==2&&rv.active==RAVE_BREAK)en_section(EN_CMD_BUILD);
        if(rv.phase==swap)track_start(rv.dest,0);
        else if(rv.phase>swap)++rv.bar;
        else if(rv.bar<rv.length-1)++rv.bar;
        if(rv.phase<= (rv.active==RAVE_MIX?rv.mix_bars:6))return;
        rv.phase=0;
        if(!rv.next)return;
    }
    if(en_outro)return;
    if(rv.next){
        if(rv.browsing && (uint32_t)(plat_ms()-rv.turned)<350u)return;
        int style=rv.next-1;
        rv.next=rv.browsing=0;
        begin_transition(style);return;
    }
    if(rv.variant){variation(rv.variant);rv.variant=0;}
    if(en_frozen||!rv.macro[3]||rv.mode==2)return;
    int b=++rv.bar;
    int lead=rv.transition==RAVE_MIX?(2<<PREF(S_MIX)):rv.transition==RAVE_BREAK?5:0;
    if(b>=rv.length-lead){
        int s=rv.style;
        if(!rv.mode){
            s=plan_next();
            if(PREF(S_JOURNEY)==FREE)auto_style(rv.style,1);
        }
        begin_transition(s);return;
    }
    perform_bar(b);
    if(b==16)macros(-1);
    if(b==setplan.groove&&!(rv.locks&4))param(P_AC_CUT,24+rv.macro[1]*2/3);
    if(b==setplan.groove+8&&!(rv.locks&8))param(P_PAD,rv.macro[2]*4/5);
    if(b==rv.length-24&&!rv.mode){
        int next=plan_next();
        target(auto_tempo(styles[next].bpm));
    }

    if(!(b%32)&&setplan.stage==GROOVE&&dice()%100u<(unsigned)rv.macro[3])variation(3);

    if(b==setplan.release) param(P_DRIVE,25+rv.macro[0]/2+PREF(S_DRIVE)-50);
}
