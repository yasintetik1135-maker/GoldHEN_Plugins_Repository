#include <cstdio>
#include <sstream>
#include <cstring>
#include <orbis/libkernel.h>
#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include "graphics.h"

std::stringstream debugLogStream;
static int selectedProfile = 1;
static bool padConnected = false;
static const char* profileNames[3] = {"PERFORMANCE", "BALANCED", "QUALITY"};

static const unsigned char font[36][5] = {
{0x7e,0x11,0x11,0x11,0x7e},{0x7f,0x49,0x49,0x49,0x36},
{0x3e,0x41,0x41,0x41,0x22},{0x7f,0x41,0x41,0x22,0x1c},
{0x7f,0x49,0x49,0x49,0x41},{0x7f,0x09,0x09,0x09,0x01},
{0x3e,0x41,0x49,0x49,0x7a},{0x7f,0x08,0x08,0x08,0x7f},
{0x00,0x41,0x7f,0x41,0x00},{0x20,0x40,0x41,0x3f,0x01},
{0x7f,0x08,0x14,0x22,0x41},{0x7f,0x40,0x40,0x40,0x40},
{0x7f,0x02,0x0c,0x02,0x7f},{0x7f,0x04,0x08,0x10,0x7f},
{0x3e,0x41,0x41,0x41,0x3e},{0x7f,0x09,0x09,0x09,0x06},
{0x3e,0x41,0x51,0x21,0x5e},{0x7f,0x09,0x19,0x29,0x46},
{0x46,0x49,0x49,0x49,0x31},{0x01,0x01,0x7f,0x01,0x01},
{0x3f,0x40,0x40,0x40,0x3f},{0x1f,0x20,0x40,0x20,0x1f},
{0x3f,0x40,0x38,0x40,0x3f},{0x63,0x14,0x08,0x14,0x63},
{0x07,0x08,0x70,0x08,0x07},{0x61,0x51,0x49,0x45,0x43},
{0x3e,0x51,0x49,0x45,0x3e},{0x00,0x42,0x7f,0x40,0x00},
{0x42,0x61,0x51,0x49,0x46},{0x21,0x41,0x45,0x4b,0x31},
{0x18,0x14,0x12,0x7f,0x10},{0x27,0x45,0x45,0x45,0x39},
{0x3c,0x4a,0x49,0x49,0x30},{0x01,0x71,0x09,0x05,0x03},
{0x36,0x49,0x49,0x49,0x36},{0x06,0x49,0x49,0x29,0x1e}
};

static void rect(Scene2D* s,int x,int y,int w,int h,Color c){
    s->DrawRectangle(x,y,w,h,c);
}
static void txt(Scene2D* s,int x,int y,const char* t,int scale,Color c){
    for(;*t;t++,x+=6*scale){
        char ch=*t;
        if(ch>='a'&&ch<='z') ch-=32;
        int n=(ch>='A'&&ch<='Z')?ch-'A':
              (ch>='0'&&ch<='9')?26+ch-'0':-1;
        if(n<0) continue;
        for(int col=0;col<5;col++)
            for(int row=0;row<7;row++)
                if(font[n][col]&(1<<row))
                    rect(s,x+col*scale,y+row*scale,scale,scale,c);
    }
}
static void draw(Scene2D* s){
    Color bg={9,14,27}, panel={19,29,49}, cyan={0,220,220};
    Color white={235,244,255}, muted={115,140,165}, green={50,220,145};
    rect(s,0,0,1920,1080,bg);
    rect(s,0,0,1920,8,cyan);
    rect(s,70,60,1780,130,panel);
    txt(s,110,95,"TURBOSCALE",5,white);
    txt(s,112,160,"PS4 PERFORMANCE CONTROL",2,cyan);
    rect(s,70,235,1780,250,panel);
    txt(s,110,275,"SYSTEM STATUS",3,cyan);
    txt(s,110,355,"FPS MONITOR",3,white);
    txt(s,110,420,"WAITING FOR GAME DATA",2,muted);
    rect(s,1000,320,760,100,{12,45,47});
    txt(s,1050,350,"READY",4,green);
    rect(s,70,535,550,400,panel);
    rect(s,685,535,550,400,panel);
    rect(s,1300,535,550,400,panel);
    txt(s,110,580,"GAME PROFILE",3,cyan);
    txt(s,110,665,profileNames[selectedProfile],3,white);
    txt(s,725,580,"TEMPERATURE",3,cyan);
    txt(s,725,665,"NOT CONNECTED",2,muted);
    txt(s,1340,580,"FRAME TOOLS",3,cyan);
    txt(s,1340,665,"COMING SOON",3,white);
    rect(s,70,970,1780,3,cyan);
    txt(s,85,1000,padConnected?"CONTROLLER CONNECTED":"CONTROLLER NOT CONNECTED",2,muted);
}
int main()
{
    setvbuf(stdout, nullptr, _IONBF, 0);

    Scene2D* scene = new Scene2D(1920, 1080, 4);

    if (!scene->Init(0xC000000, 2)) {
        printf("TurboScale: VideoOut initialization failed\n");
        for (;;) sceKernelUsleep(1000000);
    }

    int pad = -1, userID = -1;
    if (scePadInit() == 0) {
        OrbisUserServiceInitializeParams param = {};
        param.priority = ORBIS_KERNEL_PRIO_FIFO_LOWEST;
        if (sceUserServiceInitialize(&param) == 0 &&
            sceUserServiceGetInitialUser(&userID) == 0)
            pad = scePadOpen(userID, 0, 0, nullptr);
    }

    uint32_t previousButtons = 0;
    int frame = 0;

    for (;;) {
        if (pad >= 0) {
            OrbisPadData state = {};
            if (scePadReadState(pad, &state) == 0 && state.connected) {
                padConnected = true;
                uint32_t pressed = state.buttons & ~previousButtons;
                if (pressed & ORBIS_PAD_BUTTON_LEFT)
                    selectedProfile = (selectedProfile + 2) % 3;
                if (pressed & ORBIS_PAD_BUTTON_RIGHT)
                    selectedProfile = (selectedProfile + 1) % 3;
                previousButtons = state.buttons;
            } else {
                padConnected = false;
                previousButtons = 0;
            }
        }
        scene->SetActiveFrameBuffer(frame % 2);
        draw(scene);
        scene->SubmitFlip(frame);
        scene->FrameWait(frame);
        ++frame;
    }

    return 0;
}
