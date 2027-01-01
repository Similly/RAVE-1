/* SPDX-License-Identifier: GPL-3.0-only
 * One small UI-side planner. The audio thread only receives the winning score. */
enum { FREE,PROGRESSIVE,WAVES,PEAK,FESTIVAL,AFTERHOURS,SURPRISE };
enum { INTRO,GROOVE,DEVELOP,BREAKDOWN,BUILD,DROP,RELEASE,OUTRO };
static const char *const journeys[]={"Free","Progressive","Waves","Peak Time","Festival","Afterhours","Surprise"};
static const char *const phases[]={"INTRO","GROOVE","DEVELOP","BREAK","BUILD","DROP","RELEASE","OUTRO"};
static const int minutes[]={0,30,60,90,120,180};
typedef struct {int style,bpm,root,energy,breaks,acid,theme;} Record;
typedef struct {int style,energy,bpm,step,cost;} Candidate;
typedef struct {
    Record recent[16];
    int count,head,planned,stage,theme,recall,build;
    int start[2],rise[2],drop[2],intro,groove,outro,release;
    Candidate next;
    unsigned random;
} Director;
static Director setplan;
static unsigned pick(unsigned n){
    setplan.random=1664525u*setplan.random+1013904223u;
    return (setplan.random>>8)%n;
}
static int distance(int a,int b){return a>b?a-b:b-a;}
static Record *past(int i){return &setplan.recent[(setplan.head+15-i)&15];}
static void remember_track(void){
    Director *d=&setplan;
    Record *r=&d->recent[d->head];
    r->style=rv.style;r->root=proj.par[P_ROOT];r->bpm=proj.par[P_TEMPO];
    r->energy=rv.macro[0];r->acid=rv.macro[1];r->breaks=rv.form;r->theme=d->theme;
    d->head=(d->head+1)&15;if(d->count<16)d->count++;
}
static int journey_energy(void){
    static const int wave[]={48,62,76,88,68,54};
    static const int festival[]={54,76,96,60,85,99};
    int i=rv.track,limit=minutes[PREF(S_DURATION)]*60;
    int pct=limit?(int)en_elapsed*100/limit:0;
    if(limit&&pct>90)return 60-(pct-90)*2;
    switch(PREF(S_JOURNEY)){
    case PROGRESSIVE:return 40+(limit?pct*3/5:(i%12)*5);
    case WAVES:return wave[i%6];
    case PEAK:return i%5?92:72;
    case FESTIVAL:return festival[i%6];
    case AFTERHOURS:return 35+wave[i%6]/4;
    case SURPRISE:return 40+pick(58);
    default:return styles[rv.style].energy;
    }
}
/* Twelve variants, including every enabled style. Rank by energy, tempo,
 * key direction and history. Draw from the three closest fits. */
static Candidate choose_track(void){
    int allowed[9],n=0;
    for(int i=0;i<9;i++)if(PREF(S_ALLOW+i))allowed[n++]=i;
    if(!n)allowed[n++]=rv.style;
    int goal=journey_energy(),continuity=PREF(S_CONTINUITY),diversity=PREF(S_DIVERSITY);
    Candidate best[3]={{0,0,0,0,100000},{0,0,0,0,100000},{0,0,0,0,100000}};
    for(int i=0;i<12;i++){
        int id=allowed[i<n?i:(int)pick(n)];
        const RaveStyle *s=&styles[id];
        int energy=limit100((s->energy+2*goal)/3+(int)pick(11)-5);
        int bpm=auto_tempo(s->bpm);
        if(PREF(S_CURVE)==1)energy=58;
        if(PREF(S_CURVE)==2)energy=limit100(40+6*id);
        if(PREF(S_CURVE)==3)energy=(rv.track&1)?85:55;
        int step=pick(2)?7:5;
        int cost=distance(goal,s->energy)*3+distance(energy,goal)*2;
        cost+=continuity*(distance(bpm,proj.par[P_TEMPO])*5+distance(energy,rv.macro[0]))/100;
        if(id==rv.style)cost+=2*diversity;
        if(s->acid>55&&rv.macro[1]>55&&setplan.count&&past(0)->acid>55)cost+=35;
        for(int j=0;j<setplan.count;j++){
            Record *r=past(j);
            if(r->style==id)cost+=diversity/(j+1);
            if(PREF(S_KEY_AUTO)&&r->root==(proj.par[P_ROOT]+step)%12)cost+=diversity/(j+2);
            if(j<3&&distance(r->energy,energy)<5&&distance(r->bpm,bpm)<3)cost+=diversity/8;
        }
        Candidate c={id,energy,bpm,step,cost};
        for(int j=0;j<3;j++)if(c.cost<best[j].cost){
            Candidate tmp=best[j];best[j]=c;c=tmp;
        }
    }
    int w=pick(100);
    return best[w<65?0:w<90?1:2];
}
static int plan_next(void){
    Director *d=&setplan;
    if(!d->planned||!PREF(S_ALLOW+d->next.style)){
        if(PREF(S_JOURNEY)==FREE){
            int s=auto_style(rv.style,0);
            d->next=(Candidate){s,styles[s].energy,auto_tempo(styles[s].bpm),0,0};
        }else d->next=choose_track();
        d->planned=1;
    }
    return d->next.style;
}
static void arrange(void){
    Director *d=&setplan;
    int mode=PREF(S_ARRANGE),journey=rv.mode?FREE:PREF(S_JOURNEY);
    int long_break=(journey==FESTIVAL||rv.style==4||rv.style==6);
    int short_break=(rv.style>=7||journey==PEAK);
    if(!PREF(S_BREAKS)){
        if(journey==AFTERHOURS||rv.style==0)rv.form=pick(2);
        if(journey==FESTIVAL)rv.form=2;
        if(d->count&&past(0)->breaks==2&&journey!=FESTIVAL)rv.form=0;
        if(mode==1)rv.form=0;
        if(mode==2)rv.form=2;
    }
    d->intro=8+8*pick(4);d->groove=d->intro+16+8*pick(4);
    d->outro=rv.length-8-8*pick(2);d->release=d->outro-8-8*pick(2);
    d->build=long_break?8:4;
    if(journey==AFTERHOURS&&rv.length>=192)d->outro=rv.length-24;
    if(d->release>d->outro-8)d->release=d->outro-8;
    for(int i=0;i<rv.form;i++){
        int split=rv.form==2&&i==0?rv.length/3:rv.length*2/3;
        d->start[i]=(split/8)*8+8*(int)pick(2);
        int span=long_break?16:short_break?4:8+4*(int)pick(2);
        if(d->start[i]+span+d->build>d->release-16)d->start[i]=d->release-16-span-d->build;
        d->rise[i]=d->start[i]+span;d->drop[i]=d->rise[i]+d->build;
    }
    if(rv.form&&d->groove>d->start[0]-8)d->groove=d->start[0]-8;
    if(d->intro>d->groove-16)d->intro=d->groove-16;
    d->stage=INTRO;
}
static void perform_bar(int b){
    Director *d=&setplan;
    int stage=b<d->intro?INTRO:b<d->groove?GROOVE:DEVELOP;
    if(b>=d->release)stage=RELEASE;
    if(b>=d->outro)stage=OUTRO;
    for(int i=0;i<rv.form;i++){
        if(b==d->start[i])en_section(EN_CMD_BREAK);
        if(b==d->rise[i])en_build(d->build);
        if(b>=d->start[i]&&b<d->rise[i])stage=BREAKDOWN;
        if(b>=d->rise[i]&&b<d->drop[i])stage=BUILD;
        if(b>=d->drop[i]&&b<d->release)
            stage=b<d->drop[i]+24?DROP:b<d->drop[i]+48?GROOVE:DEVELOP;
    }
    if(stage!=d->stage){
        d->stage=stage;
        if(stage==DROP||stage==DEVELOP){
            if(!(rv.locks&4)&&pick(100)<PREF(S_MEMORY))rave_motif=3;
        }
    }
}
