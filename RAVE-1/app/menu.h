/* SPDX-License-Identifier: GPL-3.0-only
 * One list, four rows per page. SELECT walks every row, K2 jumps pages.
 * The same actions are used by the panel shortcuts and the menu. */
enum { M_THEME=S_COUNT,M_MIDI,M_TUNE,M_VERSION,M_RESET,M_ALLOWED,M_SLOT,M_LOAD,M_STORE,
       M_NEW,M_VAR,M_UNDO,M_LOCK,M_HELP=M_LOCK+4,M_FAV,M_GO_GEN,M_SETTINGS,M_ACTIONS,
       M_PLAYBACK,M_BASS,M_MOD,M_SPACE,M_PAD,M_ACID,M_SEQ,M_FX,M_KEYS,M_MAP,M_LIVE,M_HAND,M_DRUMEDIT,M_REMOTE,M_COUNT };
typedef struct { int key; const char *label,*hint; } Entry;
typedef struct { const char *name; Entry row[4]; } Page;
enum { PG_PLAY,PG_MIX,PG_GEN,PG_AUTO,PG_AUDIO,PG_SOUND,PG_SYSTEM,PG_ABOUT,
       PG_LOCK,PG_TOOLS,PG_KEYS,PG_STYLES,PG_STYLES2,PG_STYLES3,PG_FAV,PG_TRACK,PG_MAP,PG_PADS,PG_PADS2,PG_PADS3,PG_PADS4,PG_SHORT,PG_MOVEMENT,PG_DIRECTOR,PG_COMPOSE,PG_COUNT };
static const Page pages[PG_COUNT]={
 {"Playback",{{S_MODE,"Mode",""},{S_PLAY,"Autoplay","Start playing on power-up."},
    {S_STYLE,"Start style","Style loaded on power-up."},{S_TEMPO,"Start BPM","Tempo loaded on power-up."}}},
 {"Transitions",{{S_TRANS,"Change",""},{S_MIX,"Mix bars","Length of MIX transitions."},
    {S_RAMP,"BPM ramp","Bars to reach the new tempo."},{M_ACTIONS,"Quick actions","Locks and performance controls."}}},
 {"Generator",{{S_LENGTH,"Track bars","Applies from the next track."},{S_BREAKS,"Breaks","Planned breaks per new track."},
    {S_EVOLVE,"Variation","Zero holds the current groove."},{M_NEW,"New track","Queue a new track in this style."}}},
 {"Auto set",{{S_LOW,"Min BPM","Lower tempo limit in AUTO."},{S_HIGH,"Max BPM","Upper tempo limit in AUTO."},
    {S_CURVE,"Energy","Energy for each new AUTO track."},{M_ALLOWED,"Styles","Choose which styles AUTO visits."}}},
 {"Audio",{{S_MASTER,"Master","Output trim before the volume pot."},{S_DRIVE,"Drive","50 follows the Energy knob."},
    {S_RUMBLE,"Rumble","50 follows the kick profile."},{S_DUCK,"Sidechain","How far the kick ducks the mix."}}},
 {"Sound",{{S_LIMIT,"Limiter","Soft ceiling for the stereo mix."},{S_ROOT,"Root","Transpose the tonal center."},
    {S_SCALE,"Scale","Note pool for generated parts."},{M_SPACE,"Echo / reverb","Edit space and echo controls."}}},
 [PG_DIRECTOR]={"Set director",{{S_JOURNEY,"Journey",""},{S_DURATION,"Set length","Playing time, including outro."},
    {S_DIVERSITY,"Diversity","Avoid recently played styles."},{S_CONTINUITY,"Continuity","Prefer small tempo changes."}}},
 [PG_COMPOSE]={"Composition",{{S_IDENTITY,"Style identity","Follow the style rhythm closely."},{S_COMPLEX,"Complexity","More hits and octave changes."},
    {S_MEMORY,"Motif memory","Recall and revisit acid themes."},{S_ARRANGE,"Arrangement","Auto, steady or dramatic."}}},
 [PG_MOVEMENT]={"Key movement",{{S_KEY_JAM,"JAM",""},{S_KEY_AUTO,"AUTO",""},
    {S_KEY_LIVE,"LIVE",""},{S_ROOT,"Root","Set the current and startup root."}}},
 [PG_SYSTEM]={"System",{{M_THEME,"Theme","Choose display colors."},{S_GLOW,"Key glow","Light the inactive panel keys."},
    {M_MIDI,"MIDI out","Send generated notes over MIDI."},{M_TUNE,"Tune","Fine tune the pitch in cents."}}},
 {"Device",{{M_VERSION,"Firmware","RAVE-1 for the M-VAVE FM-1."},{M_HELP,"Panel guide","Find sounds, effects and controls."},
    {M_FAV,"Favorites","Save or load sound settings."},{M_RESET,"Reset settings","Keep favorites. Restore defaults."}}},
 {"Part locks",{{M_LOCK,"Drums","Keep the drum kit and pattern."},{M_LOCK+1,"Bass","Keep the current bass figure."},
    {M_LOCK+2,"Acid","Keep the acid pattern."},{M_LOCK+3,"Melody","Keep the current pad sound."}}},
 {"Performance",{{M_VAR,"Variation","Queue a bass and acid variation."},{M_UNDO,"Undo","Restore the previous variation."},
    {M_GO_GEN,"Generator","Set length, breaks and variation."},{M_PLAYBACK,"Playback","Select JAM, AUTO or LIVE."}}},
 {"Panel guide",{{M_PAD,"ENV   Sounds","Pad level, tone and envelope."},{M_MOD,"LFO   Modulation","Shape the pad modulation."},
    {M_ACID,"ARP   Melody","Acid sound and melodic patterns."},{M_SEQ,"SEQ   Rhythm","Drums and bass controls."}}},
 {"Styles  1/3",{{S_ALLOW,0,0},{S_ALLOW+1,0,0},{S_ALLOW+2,0,0},{S_ALLOW+3,0,0}}},
 {"Styles  2/3",{{S_ALLOW+4,0,0},{S_ALLOW+5,0,0},{S_ALLOW+6,0,0},{S_ALLOW+7,0,0}}},
 {"Styles  3/3",{{S_ALLOW+8,0,0},{M_SETTINGS,"Auto set","Return to tempo and energy."},
    {M_FX,"FX   Effects","Open the performance effects."},{M_BASS,"Bass","Edit bass sound and envelopes."}}},
 {"Favorites",{{M_SLOT,"Slot","Choose one of ten locations."},{M_LOAD,"Load","Recall the stored sound and drums."},
    {M_STORE,"Save here","Save sounds and drum patterns."},{M_PLAYBACK,"Settings","Open playback preferences."}}},
 {"Track",{{M_NEW,"New track","Generate a track in this style."},{M_VAR,"New variation","Change the bass and acid lines."},
    {M_GO_GEN,"Generator","Set length, breaks and variation."},{M_ACTIONS,"Part locks","Protect selected parts."}}},
 {"Panel guide",{{M_PLAYBACK,"GLO   Settings","Browse settings with SELECT."},{M_FAV,"SAVE   Favorites","Choose a slot, save or load."},
    {M_LIVE,"EDIT   Track","Generate a track or variation."},{M_KEYS,"White keys","See all 16 performance keys."}}},
 {"White keys 1/4",{{M_MAP,"01   Kick","Toggle the kick drum."},{M_MAP,"02   Rumble","Toggle the kick tail."},
    {M_MAP,"03   Bass","Toggle the bass."},{M_MAP,"04   Hats","Toggle both hi-hats."}}},
 {"White keys 2/4",{{M_MAP,"05   Clap","Toggle the clap."},{M_MAP,"06   Percussion","Toggle extra percussion."},
    {M_MAP,"07   Acid","Toggle the acid line."},{M_MAP,"08   Melody","Toggle pad and pluck."}}},
 {"White keys 3/4",{{M_MAP,"09   Noise","Toggle the noise layer."},{M_MAP,"10   Fill","Hold for a drum fill."},
    {M_MAP,"11   Acid variation","Change the acid figure."},{M_MAP,"12   Bass variation","Change the bass figure."}}},
 {"White keys 4/4",{{M_MAP,"13   Breakdown","Drop the drums next bar."},{M_MAP,"14   Build","Four bars before the drop."},
    {M_MAP,"15   Drop","Start a build or drop early."},{M_MAP,"16   Next style","Cue the following style."}}},
 {"More controls",{{M_MAP,"REC   Hold","Hold the groove. PLAY stops."},{M_HAND,"Manual voice","SEL + ENV on a sound page."},
    {M_DRUMEDIT,"Edit drum steps","Hold SEQ or press EDIT here."},{M_REMOTE,"USB remote","SEL + GLO on the hardware."}}}
};
static struct {
    int open,page,row,slot,confirm,notice,quick;
    uint32_t drawn;
} menu;
static int menu_key(void){return pages[menu.page].row[menu.row].key;}
static void menu_open(int page){
    menu.open=1;menu.page=page;menu.row=menu.confirm=menu.notice=0;menu.drawn=0;
    ui.help=ui.fx_menu=0;ui.msg_until=0;
    if(page==PG_FAV)menu.slot=proj.piece;
}
static void menu_close(void){
    menu.open=menu.confirm=menu.notice=0;
    ui.sig[0]=ui.sig[1]=ui.sig[2]=0;
    ui.msg_until=0;
}
static int enabled_styles(void){
    int n=0;
    for(int i=0;i<9;i++)n+=PREF(S_ALLOW+i);
    return n;
}
static int menu_par(int k){return k==M_THEME?P_THEME:k==M_MIDI?P_MIDI:P_TUNE;}
static void remember(void){
    PREF(S_MODE)=rv.mode;PREF(S_TRANS)=rv.transition;
    for(int i=0;i<6;i++)if(rv.ramp==ramps[i])PREF(S_RAMP)=i;
    project_globals();
    ui.act_t=plat_ms();
}
static void menu_apply(int k){
    if(k==S_DURATION)en_duration(minutes[PREF(k)]);
    if(k==S_MODE||k==S_JOURNEY||k==S_LOW||k==S_HIGH||k==S_DIVERSITY||k==S_CONTINUITY||
       (k>=S_ALLOW&&k<S_MASTER))setplan.planned=0;
    if(k==S_MODE)rv.mode=PREF(k);
    if(k==S_TRANS)rv.transition=PREF(k);
    if(k==S_RAMP){rv.ramp=ramps[PREF(k)];target(rv.target);}
    if(k==S_EVOLVE){
        rv.macro[3]=PREF(k);macros(3);en_freeze(!rv.macro[3]);
    }
    if(k==S_ROOT){param(P_ROOT,PREF(k));rv.key_age=0;}
    if(k==S_KEY_AUTO+rv.mode)rv.key_age=0;
    if(k==S_SCALE)set_mode(PREF(k));
    if(k==S_LOW||k==S_HIGH||k==S_MODE){
        if(!rv.mode)target(auto_tempo(rv.target));
    }
    if(k==S_DRIVE)param(P_DRIVE,10+rv.macro[0]*3/5+PREF(k)-50);
    if(k>=S_MASTER&&k<=S_LIMIT)apply_output();
}
static void menu_change(int delta){
    int k=menu_key(),v;
    menu.confirm=menu.notice=0;menu.drawn=0;
    if(k<S_COUNT){
        const range_t *r=&ranges[k];
        v=(k==S_ROOT?proj.par[P_ROOT]:PREF(k))+delta;
        v=v<r->min?r->min:v>r->max?r->max:v;
        if(k>=S_ALLOW&&k<S_MASTER&&!v&&PREF(k)&&enabled_styles()==1){
            menu.notice=1;return;
        }
        if(k==S_DURATION&&v&&!en_finished&&minutes[v]*60<=(int)en_elapsed){
            while(v>0&&v<5&&minutes[v]*60<=(int)en_elapsed)v+=delta<0?-1:1;
            if(minutes[v]*60<=(int)en_elapsed)v=0;
        }
        if(k==S_LOW&&v>PREF(S_HIGH))v=PREF(S_HIGH);
        if(k==S_HIGH&&v<PREF(S_LOW))v=PREF(S_LOW);
        if(PREF(k)==v && k!=S_ROOT)return;
        PREF(k)=v;menu_apply(k);
    }else if(k>=M_LOCK&&k<M_LOCK+4){
        int bit=1<<(k-M_LOCK);
        rv.locks=delta>0?rv.locks|bit:rv.locks&~bit;
        rave_locks=rv.locks;return;
    }else if(k==M_SLOT){
        menu.slot=(menu.slot+NPIECES+delta%NPIECES)%NPIECES;return;
    }else if(k==M_THEME||k==M_MIDI||k==M_TUNE){
        int p=menu_par(k);param(p,proj.par[p]+delta);
    }else return;
    remember();
}
static void menu_action(void){
    int k=menu_key();
    menu.drawn=0;
    if(k==M_LOAD&&!project_saved(menu.slot)){menu.notice=3;return;}
    if(k==M_RESET||k==M_STORE||k==M_LOAD){
        if(!menu.confirm){menu.confirm=1;return;}
        menu.confirm=0;
    }
    switch(k){
    case M_ALLOWED:menu_open(PG_STYLES);return;
    case M_SETTINGS:menu_open(PG_AUTO);return;
    case M_ACTIONS:menu_open(PG_LOCK);return;
    case M_GO_GEN:menu_open(PG_GEN);return;
    case M_HELP:menu_open(PG_KEYS);return;
    case M_KEYS:menu_open(PG_PADS);return;
    case M_LIVE:menu_open(PG_TRACK);return;
    case M_DRUMEDIT:menu_close();set_view(V_SEQ);return;
    case M_MAP:case M_HAND:case M_REMOTE:case M_VERSION:return;
    case M_FAV:menu_open(PG_FAV);return;
    case M_PLAYBACK:menu_open(PG_PLAY);return;
    case M_RESET:
        defaults(&bank.prefs);
        param(P_THEME,0);param(P_TUNE,0);param(P_MIDI,1);
        for(int i=0;i<S_COUNT;i++)menu_apply(i);
        rv.locks=rave_locks=0;remember();menu_open(PG_PLAY);menu.notice=2;return;
    case M_LOAD:
        if(rv.phase){menu.notice=4;return;}
        menu_close();
        keep();proj.slot[menu.slot]=bank.slot[menu.slot];proj.piece=menu.slot;
        take(menu.slot);project_apply();en_regrow();rv.next=rv.remaining=0;
        rv.target=proj.par[P_TEMPO];
        say("LOADED",piece_name(menu.slot));return;
    case M_STORE:
        menu_close();
        keep();proj.piece=menu.slot;piece_store();return;
    case M_NEW:
        menu_close();
        if(!en_playing)track_start(rv.style,0);else cue_track(rv.style,0);
        say("NEW TRACK",en_playing?transitions[rv.transition]:"READY");return;
    case M_VAR:menu_close();rv.variant=3;say("VARIATION","NEXT BAR");return;
    case M_UNDO:
        if(rv.undoWave<0){menu.notice=5;return;}
        menu_close();shift_key(WHITE_KEY[6]);return;
    case M_PAD:case M_ACID:case M_BASS:case M_SPACE:case M_MOD:case M_SEQ:case M_FX:
        menu_close();
        if(k==M_FX)ui.fx_menu=1;
        else set_view(k==M_PAD?V_PAD:k==M_ACID?V_ACID:k==M_BASS?V_DRONE:
                      k==M_SPACE?V_SPACE:k==M_MOD?V_PADLFO:V_DRUMS);
        return;
    default:break;
    }
    if(k<S_COUNT&&ranges[k].max-ranges[k].min<10)menu_change(PREF(k)==ranges[k].max?-255:1);
    else if(k<S_COUNT)return;
    else if(k>=M_LOCK&&k<M_LOCK+4)menu_change(rv.locks&(1<<(k-M_LOCK))?-1:1);
    else menu_change(1);
}
/* Keep the settings loop short. Subpages form their own local lists. */
static const uint8_t main_pages[]={PG_PLAY,PG_MIX,PG_GEN,PG_AUTO,PG_AUDIO,PG_SOUND,PG_MOVEMENT,PG_SYSTEM,PG_ABOUT,PG_DIRECTOR,PG_COMPOSE};
static const uint8_t style_pages[]={PG_STYLES,PG_STYLES2,PG_STYLES3};
static const uint8_t guide_pages[]={PG_KEYS,PG_MAP,PG_PADS,PG_PADS2,PG_PADS3,PG_PADS4,PG_SHORT};
static const uint8_t lock_pages[]={PG_LOCK,PG_TOOLS};
static const uint8_t one_page[]={PG_FAV,PG_TRACK};
static const uint8_t *menu_group(int *count,int *index){
    const uint8_t *list=main_pages;int n=sizeof main_pages;
    if(menu.page==PG_KEYS||(menu.page>=PG_MAP&&menu.page<=PG_SHORT)){list=guide_pages;n=sizeof guide_pages;}
    if(menu.page>=PG_STYLES&&menu.page<=PG_STYLES3){list=style_pages;n=sizeof style_pages;}
    if(menu.page==PG_LOCK||menu.page==PG_TOOLS){list=lock_pages;n=sizeof lock_pages;}
    if(menu.page==PG_FAV||menu.page==PG_TRACK){list=one_page+(menu.page==PG_TRACK);n=1;}
    *count=n;*index=0;
    for(int i=0;i<n;i++)if(list[i]==menu.page)*index=i;
    return list;
}
static void menu_move(int rows,int pages_delta){
    int n,index;
    const uint8_t *list=menu_group(&n,&index);
    if(n==1&&pages_delta){menu_open(PG_PLAY);return;}
    int pos=index*4+menu.row;
    if(pages_delta)pos=(index+pages_delta%n)*4;
    pos=(pos+rows%(4*n)+4*n)%(4*n);
    menu.page=list[pos/4];menu.row=pos%4;
    menu.drawn=menu.confirm=menu.notice=0;
}
static void menu_input(uint32_t btn,uint32_t keys){
    uint32_t down=btn&~ui.btn;
    ui.btn=btn;ui.keys=keys;ui.shift_keys=keys;ui.btn_used=btn;
    int row=plat_enc(EN_SELECT),delta=plat_enc(EN_K1),page=plat_enc(EN_K2);
    plat_enc(EN_K3);plat_enc(EN_K4);plat_enc(EN_PRESET);plat_enc(EN_ALGO);
    if(row||delta||page||down)ui.act_t=plat_ms();
    if(down>>B_HOME&1u){
        if(menu.confirm){menu.confirm=menu.drawn=0;return;}
        menu_close();return;
    }
    for(int i=0;i<NB;i++)if((down>>i&1u)&&(i==B_ENV||i==B_LFO||i==B_ARP||i==B_SEQ||i==B_FX)){
        menu_close();button(i);
        ui.down_t[i]=plat_ms();
        if(i==B_SEQ)ui.seq_held=0;
        return;
    }
    if(down>>B_PLAY&1u)button(B_PLAY);
    if(down>>B_REC&1u)button(B_REC);
    if(down>>B_GLO&1u)page++;
    if(row||page)menu_move(row,page);
    if(delta)menu_change(delta);
    if(down>>B_EDIT&1u){menu_action();return;}
    if(down>>B_SAVE&1u){
        ui.save_held=1;
        if(menu.page==PG_FAV&&menu_key()==M_STORE)menu_action();
        else {menu_open(PG_FAV);menu.row=2;}
    }
    midi_in();
}
