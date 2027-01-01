/* SPDX-License-Identifier: GPL-3.0-only
 * Stored after the legacy slots. Keep indices stable within this format. */
enum {
    S_MODE,S_PLAY,S_STYLE,S_TEMPO,S_TRANS,S_MIX,S_RAMP,S_LENGTH,S_BREAKS,
    S_EVOLVE,S_ROOT,S_SCALE,S_LOW,S_HIGH,S_CURVE,S_ALLOW,S_MASTER=S_ALLOW+9,
    S_DRIVE,S_RUMBLE,S_DUCK,S_LIMIT,S_GLOW,S_KEY_AUTO,S_KEY_JAM,S_KEY_LIVE,
    S_JOURNEY,S_DURATION,S_DIVERSITY,S_CONTINUITY,S_IDENTITY,S_COMPLEX,S_MEMORY,S_ARRANGE,S_COUNT
};
typedef struct { uint8_t min,max,def; } range_t;
static const range_t ranges[S_COUNT]={
    {0,2,1},{0,1,1},{0,8,3},{70,190,142},
    {0,2,0},{0,2,1},{0,5,3},{0,4,0},{0,3,0},
    {0,100,48},{0,11,5},{0,7,5},{70,190,130},{70,190,155},{0,3,0},
    {0,1,1},{0,1,1},{0,1,1},{0,1,1},{0,1,1},{0,1,1},{0,1,1},{0,1,1},{0,1,1},
    {0,100,100},{0,100,50},{0,100,50},{0,100,50},{0,2,0},{0,1,1},
    {0,3,2},{0,3,1},{0,3,0},
    {0,6,2},{0,5,0},{0,100,65},{0,100,75},{0,100,85},{0,100,55},{0,100,70},{0,2,0}
};
typedef struct { uint8_t version,v[S_COUNT]; } preferences_t;
static const int ramps[]={0,4,8,16,32,64};
static void defaults(preferences_t *p){
    p->version=3;
    for(int i=0;i<S_COUNT;i++)p->v[i]=ranges[i].def;
}
static int valid_settings(const preferences_t *p){
    if(p->version!=3 || p->v[S_LOW]>p->v[S_HIGH])return 0;
    for(int i=0;i<S_COUNT;i++)
        if(p->v[i]<ranges[i].min||p->v[i]>ranges[i].max)return 0;
    for(int i=0;i<9;i++)if(p->v[S_ALLOW+i])return 1;
    return 0;
}
