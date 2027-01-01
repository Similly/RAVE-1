/* SPDX-License-Identifier: GPL-3.0-only */
static const char *entry_value(int k,char *buf){
    static const char *const curves[]={"Profile","Steady","Rising","Waves"};
    static const char *const breaks[]={"Auto","None","One","Two"};
    static const char *const limits[]={"0 dB","-3 dB","-6 dB"};
    int v=k<S_COUNT?PREF(k):0;
    if(k>=S_ALLOW&&k<S_MASTER)return v?"On":"Off";
    if(k>=M_LOCK&&k<M_LOCK+4)return rv.locks&(1<<(k-M_LOCK))?"Locked":"Free";
    switch(k){
    case S_JOURNEY:return journeys[v];
    case S_DURATION:{
        static const char *const times[]={"Endless","30 min","60 min","90 min","120 min","180 min"};
        return times[v];
    }
    case S_ARRANGE:return v==0?"Auto":v==1?"Steady":"Dramatic";
    case S_MODE:return modes[rv.mode];
    case S_PLAY:case S_GLOW:return v?"On":"Off";
    case S_TRANS:return transitions[rv.transition];
    case S_STYLE:return styles[v].name;
    case S_MIX:v=4<<v;break;
    case S_RAMP:if(!rv.ramp)return "Direct";v=rv.ramp;break;
    case S_LENGTH:if(!v)return "Auto";v=128+v*32;break;
    case S_BREAKS:return breaks[v];
    case S_CURVE:return curves[v];
    case S_LIMIT:return limits[v];
    case S_KEY_AUTO:case S_KEY_JAM:case S_KEY_LIVE:{
        static const char *const names[]={"Fixed","Subtle","Harmonic","Adventurous"};
        return names[v];
    }
    case S_ROOT:return EN_NOTE_NAME[proj.par[P_ROOT]];
    case S_SCALE:return EN_MODE_NAME[v];
    case M_THEME:case M_MIDI:case M_TUNE:
        en_param_text(menu_par(k),proj.par[menu_par(k)],buf);return buf;
    case M_VERSION:return "2.0.0";
    case M_MAP:case M_HAND:case M_REMOTE:return "";
    case M_SLOT:return piece_name(menu.slot);
    case M_ALLOWED:v=enabled_styles();break;
    case M_UNDO:return rv.undoWave<0?"Empty":"EDIT";
    case M_LOAD:return project_saved(menu.slot)?"EDIT":"Empty";
    case M_STORE:return project_saved(menu.slot)?"Replace":"EDIT";
    default:if(k>=S_COUNT)return "EDIT";
    }
    itoa_u(v,buf);return buf;
}
static const char *entry_hint(const Entry *e){
    static const char *const mode_help[]={"Change styles and tempo.","Keep your style and tempo.","You cue breaks and tracks."};
    static const char *const trans_help[]={"Blend parts over several bars.","Break, build and drop.","Switch on the next downbeat."};
    static const char *const notices[]={"","Keep at least one style on.","Defaults restored.","This slot is empty.","Wait for the transition.","No variation to undo."};
    if(menu.notice)return notices[menu.notice];
    if(menu.confirm)return e->key==M_RESET?"Reset preferences only?":e->key==M_LOAD?"Load over current sounds?":"Save to this slot?";
    if(e->key>=S_KEY_AUTO&&e->key<=S_KEY_LIVE){
        static const char *const help[]={"Keep the current key.","Move every 3 to 5 tracks.","Move a fifth each track.","Wider jumps on BREAK drops."};
        return help[PREF(e->key)];
    }
    if(e->key==S_JOURNEY){
        static const char *const hints[]={"AUTO follows style order.","AUTO builds up gradually.","AUTO rises and falls in waves.","AUTO holds high energy.","AUTO favors big drops.","AUTO settles into long grooves.","AUTO varies energy freely."};
        return hints[PREF(S_JOURNEY)];
    }
    if(e->key==S_MODE)return mode_help[rv.mode];
    if(e->key==S_TRANS)return trans_help[rv.transition];
    if(e->key>=S_ALLOW&&e->key<S_MASTER)return "Use this style in AUTO.";
    return e->hint;
}
static void right_text(int x,int y,const felucca_font_t *font,const char *label,uint16_t color){
    cv_text(x-text_w(font,label),y,font,label,color);
}
static void draw_settings(void){
    const Page *page=&pages[menu.page];
    const Entry *entry=&page->row[menu.row];
    int k=entry->key;
    int action=k>=S_COUNT&&k!=M_THEME&&k!=M_MIDI&&k!=M_TUNE&&k!=M_SLOT&&!(k>=M_LOCK&&k<M_LOCK+4);
    int info=k==M_VERSION||k==M_MAP||k==M_HAND||k==M_REMOTE;
    uint32_t sig=1u+ui.theme+en_playing*16u+project_pending()*32u+256u*proj.par[P_ROOT];
    if(menu.drawn==sig)return;
    menu.drawn=sig;
    cv_begin(240,120,K_BG);
    cv_text(10,4,&FONT_M,page->name,K_TEXT);
    right_text(229,10,&FONT_XS,project_pending()?"SAVING":en_playing?"PLAY":"STOP",K_PAD);
    int count,index;
    menu_group(&count,&index);
    for(int i=0;i<count;i++)cv_rect(10+220*i/count,32,220/count-2,2,i==index?K_PAD:K_LINE);
    for(int i=0;i<4;i++){
        if(i==3){cv_blit(0,0);cv_begin(240,120,K_BG);}
        int y=i==3?1:40+i*27,selected=i==menu.row;
        const Entry *it=&page->row[i];
        const char *name=it->label?it->label:styles[it->key-S_ALLOW].name;
        char buf[24];
        const char *value=entry_value(it->key,buf);
        const felucca_font_t *f=text_w(&FONT_B,name)+text_w(&FONT_B,value)>194?&FONT_XS:&FONT_B;
        if(selected)cv_round(6,y,228,25,5,menu.confirm?K_ACC:K_PAD);
        cv_text(13,y+(f==&FONT_B?3:5),f,name,selected?K_BG:K_TEXT);
        right_text(226,y+(f==&FONT_B?3:5),f,value,selected?K_BG:K_DIM);
    }
    const char *hint=entry_hint(entry);
    int choices=(k==S_MODE||k==S_TRANS)&&!menu.notice;
    if(choices){
        for(int i=0;i<3;i++){
            int selected=i==(k==S_MODE?rv.mode:rv.transition);
            if(selected)cv_round(14+i*73,29,66,16,4,K_PANEL);
            text_c(47+i*73,29,&FONT_XS,k==S_MODE?modes[i]:transitions[i],selected?K_PAD:K_DIM);
        }
    }
    if(k==S_JOURNEY&&!menu.notice){
        static const uint8_t preview[7][12]={
            {2,3,4,5,6,7,8,9,8,7,6,5},{1,2,2,3,4,4,5,6,7,7,8,9},
            {3,5,7,9,6,4,3,5,7,9,6,4},{8,9,9,8,6,8,9,9,8,6,8,9},
            {3,6,9,4,7,10,3,6,9,4,7,10},{2,3,3,4,4,3,2,3,3,4,4,3},
            {5,2,8,6,4,9,3,6,9,5,8,2}};
        for(int i=0;i<12;i++){
            int height=preview[PREF(k)][i]+2;
            cv_rect(19+i*17,44-height,14,height,height>=10?K_ACC:K_PAD);
        }
        choices=1;
    }
    text_c(120,choices?46:36,text_w(&FONT_S,hint)>222?&FONT_XS:&FONT_S,hint,menu.confirm||menu.notice?K_ACC:K_TEXT);
    cv_rect(10,66,220,1,K_LINE);
    cv_text(10,73,&FONT_XS,"SELECT Browse",K_DIM);
    right_text(230,73,&FONT_XS,menu.confirm?"EDIT Confirm":info?"KNOB 2 Page":action?"EDIT Open":"KNOB 1 Change",K_PAD);
    cv_text(10,94,&FONT_XS,count==1?"GLO Settings":"GLO / K2 Page",K_DIM);
    right_text(230,94,&FONT_XS,menu.confirm?"HOME Cancel":"HOME Exit",K_TEXT);
    cv_blit(0,120);
}
static void draw_quick(void){
    static const char *const labels[]={"Lock drums","Lock bass","Lock acid","Lock melody","Playback","Tempo ramp","Undo","Transition"};
    static const int keys[]={M_LOCK,M_LOCK+1,M_LOCK+2,M_LOCK+3,S_MODE,S_RAMP,M_UNDO,S_TRANS};
    uint32_t sig=1+rv.locks+rv.mode*16+rv.ramp*64+rv.transition*8192+(rv.undoWave>=0)*32768;
    sig=hash(sig,ui.keys);
    if(menu.drawn==sig)return;
    menu.drawn=sig;
    cv_begin(240,120,K_BG);
    cv_text(10,2,&FONT_M,"Quick actions",K_TEXT);
    right_text(229,9,&FONT_XS,"HOLD SEL",K_PAD);
    for(int i=0;i<8;i++){
        if(i==4){cv_blit(0,0);cv_begin(240,120,K_BG);}
        int y=(i<4?31:2)+(i%4)*22;
        char num[2]={(char)('1'+i),0},buf[24];
        cv_round(10,y,19,18,4,ui.keys>>WHITE_KEY[i]&1u?K_ACC:K_PAD);
        text_c(19,y,&FONT_B,num,K_BG);
        cv_text(38,y,&FONT_S,labels[i],K_TEXT);
        const char *v=i==6?(rv.undoWave<0?"Empty":"Ready"):entry_value(keys[i],buf);
        right_text(227,y,&FONT_B,v,i<4&&!(rv.locks>>i&1)?K_DIM:K_PAD);
    }
    text_c(120,97,&FONT_XS,"Tap a lit white key",K_DIM);
    cv_blit(0,120);
}
