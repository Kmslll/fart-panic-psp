#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspgu.h>
#include <pspgum.h>
#include <math.h>
#include <string.h>
#include <stdio.h>

PSP_MODULE_INFO("Fart Panic: Classroom Crisis", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

#define W 480
#define H 272
#define PI 3.14159265f

static unsigned int __attribute__((aligned(16))) list[262144];
static unsigned int __attribute__((aligned(16))) fb0[W*H];
static unsigned int __attribute__((aligned(16))) fb1[W*H];
static unsigned int __attribute__((aligned(16))) zbuf[W*H];

typedef struct { float x,y,z; unsigned int color; } Vertex;
static Vertex quad[4];

static int outfit=0, farts=0, ended=0;
static float pressure=22.0f, timer=40.0f, cloud=0.0f, swell=0.0f;
static float blink=0.0f;
static char *outfits[]={"DIAPER","WHITE BRIEFS","PULL-UP"};

static void rect(float x,float y,float w,float h,unsigned int c) {
    quad[0]=(Vertex){x,y,0,c}; quad[1]=(Vertex){x+w,y,0,c};
    quad[2]=(Vertex){x,y+h,0,c}; quad[3]=(Vertex){x+w,y+h,0,c};
    sceGuDisable(GU_TEXTURE_2D); sceGuShadeModel(GU_FLAT);
    sceGuDrawArray(GU_TRIANGLE_STRIP, GU_COLOR_8888|GU_VERTEX_32BITF,4,0,quad);
}
static void circle(float cx,float cy,float r,unsigned int c) {
    for(int i=0;i<18;i++) {
        float a=i*2*PI/18, b=(i+1)*2*PI/18;
        quad[0]=(Vertex){cx,cy,0,c}; quad[1]=(Vertex){cx+cosf(a)*r,cy+sinf(a)*r,0,c};
        quad[2]=(Vertex){cx+cosf(b)*r,cy+sinf(b)*r,0,c};
        sceGuDrawArray(GU_TRIANGLES,GU_COLOR_8888|GU_VERTEX_32BITF,3,0,quad);
    }
}
static void text(int x,int y,const char *s,unsigned int c) { pspDebugScreenSetXY(x,y); pspDebugScreenSetTextColor(c); pspDebugScreenPuts(s); }
static void draw_scene(void) {
    sceGuStart(GU_DIRECT,list); sceGuClearColor(0xffd9e8f2); sceGuClearDepth(0); sceGuClear(GU_COLOR_BUFFER_BIT|GU_DEPTH_BUFFER_BIT);
    sceGuDisable(GU_DEPTH_TEST); sceGuDisable(GU_CULL_FACE); sceGuDisable(GU_TEXTURE_2D);
    sceGuMatrixMode(GU_PROJECTION); sceGuLoadIdentity(); sceGuOrtho(0,W,H,0,-10,10);
    sceGuMatrixMode(GU_VIEW); sceGuLoadIdentity(); sceGuMatrixMode(GU_MODEL); sceGuLoadIdentity();
    pspDebugScreenSetBase((void*)fb0); pspDebugScreenSetOffset(0); pspDebugScreenSetXY(0,0);
    pspDebugScreenSetTextColor(0xff182333); pspDebugScreenClear();
    // Classroom: back wall, floor, board, desks and windows.
    rect(0,0,480,178,0xffd7e8f5); rect(0,178,480,94,0xff9b7a5c);
    rect(35,28,410,87,0xff34495e); rect(42,35,396,73,0xff29465b);
    rect(0,0,480,10,0xfff5f0e8); rect(16,44,12,75,0xffb7d8ed); rect(452,44,12,75,0xffb7d8ed);
    for(int i=0;i<5;i++) { float x=28+i*91; rect(x,190,62,10,0xff6b4936); rect(x+7,200,7,28,0xff57402f); rect(x+48,200,7,28,0xff57402f); }
    // Adult classmates, kept abstract and fully clothed.
    for(int i=0;i<5;i++) { float x=53+i*92; circle(x,155,13,0xffd8a47e); rect(x-15,168,30,25,0xff536b86); circle(x-5,153,2,0xff222222); circle(x+5,153,2,0xff222222); rect(x-5,161,10,2,0xff713f3f); }
    // Main anthropomorphic dog: ears, head, muzzle, torso and trousers.
    circle(240,116,34,0xffb87943); circle(213,89,13,0xff8e542e); circle(267,89,13,0xff8e542e);
    circle(240,120,17,0xffe9c69c); circle(229,111,3,0xff171717); circle(251,111,3,0xff171717); circle(240,122,4,0xff29201c);
    rect(209,151,62,47,0xff3b79a8); rect(216,194,48,48,0xff34445a);
    // Outfit panel, represented as a small non-explicit costume badge.
    unsigned int oc= outfit==0?0xffe8edf1:(outfit==1?0xfffafafa:0xffd6e4f2);
    rect(218,194,44,15,oc);
    // Embarrassment swelling is a mild silhouette change, no bodily detail.
    if(swell>0.01f) { float w=20.0f*swell; circle(240-w,219,8+7*swell,0xff665f57); circle(240+w,219,8+7*swell,0xff665f57); }
    // floating cartoon stink puffs
    if(cloud>0.01f) { for(int i=0;i<3;i++){ float yy=220-cloud*30-i*12; circle(278+i*9,yy,5+cloud*3,0xffa4ad76); } }
    // UI panels
    rect(10,10,172,48,0xdd172536); rect(300,10,170,48,0xdd172536);
    pspDebugScreenSetXY(1,1); pspDebugScreenSetTextColor(0xffffffff);
    text(2,1,"FART PANIC: CLASSROOM CRISIS",0xffffffff);
    char buf[96]; snprintf(buf,sizeof(buf),"PRESSURE: %d%%   FARTS: %d/3",(int)pressure,farts); text(2,3,buf,0xffffffff);
    snprintf(buf,sizeof(buf),"TIME: %02d   OUTFIT: %s",(int)ceilf(timer),outfits[outfit]); text(2,5,buf,0xffffffff);
    text(2,8,"LEFT/RIGHT: OUTFIT   X: HOLD   O: RELEASE",0xff172536);
    text(2,9,"KEEP PRESSURE LOW. THREE SLIPS = CLASSROOM CHAOS!",0xff172536);
    if(ended) { rect(95,85,290,90,0xee172536); text(13,10,"CLASSROOM CRISIS!  RESTARTING...",0xffffffff); text(15,12,"Press START to play again",0xffffffff); }
    sceGuFinish(); sceGuSync(0,0); sceDisplayWaitVblankStart(); sceGuSwapBuffers();
}
int main(void) {
    SceCtrlData pad,old; memset(&old,0,sizeof(old)); sceCtrlSetSamplingCycle(0); sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    sceGuInit(); sceGuStart(GU_DIRECT,list); sceGuDrawBuffer(GU_PSM_8888,fb0,W); sceGuDispBuffer(W,H,fb1,W); sceGuDepthBuffer(zbuf,W); sceGuOffset(2048-W/2,2048-H/2); sceGuViewport(2048,2048,W,H); sceGuScissor(0,0,W,H); sceGuEnable(GU_SCISSOR_TEST); sceGuFinish(); sceGuSync(0,0); sceGuDisplay(GU_TRUE);
    pspDebugScreenInit();
    while(1) {
        sceCtrlReadBufferPositive(&pad,1);
        if(ended) { if((pad.Buttons&PSP_CTRL_START) && !(old.Buttons&PSP_CTRL_START)){ pressure=22; farts=0; timer=40; cloud=0; swell=0; ended=0; } draw_scene(); old=pad; sceKernelDelayThread(16000); continue; }
        if((pad.Buttons&PSP_CTRL_LEFT) && !(old.Buttons&PSP_CTRL_LEFT)) outfit=(outfit+2)%3;
        if((pad.Buttons&PSP_CTRL_RIGHT) && !(old.Buttons&PSP_CTRL_RIGHT)) outfit=(outfit+1)%3;
        if(pad.Buttons&PSP_CTRL_CROSS) pressure+=0.23f; else pressure-=0.16f;
        if(pressure<0) pressure=0; if(pressure>100) pressure=100;
        if((pad.Buttons&PSP_CTRL_CIRCLE) && !(old.Buttons&PSP_CTRL_CIRCLE) && pressure>55) { farts++; pressure=15; cloud=1.0f; }
        if(cloud>0) cloud-=0.006f; if(cloud<0) cloud=0;
        if(farts>=3) { swell=1.0f; }
        if(swell>0) { swell-=0.0015f; if(swell<0.25f) swell=0.25f; }
        timer-=0.016f; if(timer<=0) ended=1;
        draw_scene(); old=pad; sceKernelDelayThread(16000);
    }
    sceGuTerm(); sceKernelExitGame(); return 0;
}
