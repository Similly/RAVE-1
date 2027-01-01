/* SPDX-License-Identifier: GPL-3.0-only
 * Bit zero is the downbeat. Patterns live in the DSP queue until the swap. */
typedef struct {
    uint16_t bass,hats,open,perc,clap,acid,accent,lead;
    uint8_t length,slide,decay,pitch,metal,voice;
} Grammar;
static const Grammar grammar[]={
 {0x2484,0x5555,0x4040,0x4924,0x1000,0x2493,0x1041,0x1041,12,22,55,0,1,0},
 {0x4848,0x4444,0x0404,0x2082,0x1010,0x4251,0x4010,0x0411,16,18,65,1,0,0},
 {0xa64a,0xb6db,0x4444,0x96a6,0x1210,0x6a53,0x2441,0x2492,15,33,42,2,2,1},
 {0x5944,0x5555,0x4444,0x2088,0x1010,0xada7,0x4489,0x1111,16,62,45,0,1,0},
 {0x4444,0xaaaa,0x4444,0x8282,0x1010,0xb6db,0x1111,0x5555,16,54,38,2,0,2},
 {0xeeee,0xaaaa,0x4444,0x9248,0x1010,0x69a5,0x4924,0xaaaa,16,16,23,3,2,1},
 {0xcccc,0xeeee,0x4444,0x8888,0x1010,0x7777,0x4444,0x7777,16,40,52,1,1,2},
 {0x4284,0x9292,0x0404,0xa529,0x1000,0x5295,0x1081,0x4104,10,12,70,0,3,1},
 {0x4040,0x5555,0x4444,0x8822,0x1010,0x9521,0x1011,0x1010,8,22,84,0,3,0}
};
static uint16_t shape(uint16_t base,int density,int fixed){
    int identity=PREF(S_IDENTITY);
    for(int i=0;i<16;i++){
        if((fixed>>i)&1)continue;
        if((int)pick(100)>=identity) {
            if((int)pick(100)<density)base|=1u<<i;
            else base&=~(1u<<i);
        }
    }
    return base;
}
static void compose(int style){
    const Grammar *g=&grammar[style];
    int complexity=PREF(S_COMPLEX),memory=PREF(S_MEMORY);
    Director *d=&setplan;
    d->recall=d->count>=2&&(int)pick(200)<memory;
    d->theme=d->recall?past(1+pick(d->count-1))->theme:(int)pick(65536);
    if(!(rv.locks&1)){
        param(P_LANE_DEC(0),g->decay);param(P_LANE_TUNE(0),g->pitch*2-3);
        param(P_KIT_PERC,g->metal>=2?6:styles[style].kit);
        for(int i=0;i<EN_NPAT;i++){
            int density=complexity/2+i*4;
            uint16_t hats=shape(g->hats,density+20,0);
            uint16_t perc=shape(g->perc,density,0);
            if(complexity<35){hats&=0x5555;perc&=0x5555;}
            if(complexity>70)hats|=1u<<pick(16);
            if(i)perc^=1u<<pick(16);
            en_score(6*i,0x1111);
            en_score(6*i+1,shape(0x1010,density/3,0x1010));
            en_score(6*i+2,g->clap);
            en_score(6*i+3,hats&~g->open);
            en_score(6*i+4,g->open);
            en_score(6*i+5,perc);
        }
    }
    if(!(rv.locks&2))rv.gate=shape(g->bass,complexity/2,style==5?0xffff:0x1111);
    if(!(rv.locks&4)){
        param(P_AC_LEN,g->length);param(P_AC_SLIDE,g->slide);
        param(P_AC_RANGE,complexity>65?3:2);
    }
    en_score(36,shape(g->acid,complexity,1));
    en_score(37,g->accent);en_score(38,d->theme);
    en_score(39,shape(g->lead,complexity/2,0));
    en_score(40,g->voice|(g->metal<<4)|(style<<8));
    en_score(41,rv.gate);
}
