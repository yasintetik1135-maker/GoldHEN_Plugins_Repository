#include <cstdio>
#include <sstream>
#include <cstring>
#include <orbis/libkernel.h>
#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include "graphics.h"

std::stringstream debugLogStream;
static int selectedProfile = 1;
static int activeProfile = 1;
static int profileCursor = 1;
static int selectedMenu = 0;
static int activePage = 0;
static int profileCursor = 1;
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
    Color bg={8,12,21}, panel={19,27,42}, cyan={0,220,220};
    Color white={235,242,250}, muted={120,140,160};
    Color green={130,220,130}, focus={24,70,83};

    rect(s,0,0,1920,1080,bg);
    rect(s,0,0,1920,6,cyan);

    rect(s,40,30,1840,115,panel);
    txt(s,80,55,"TURBOSCALE",5,white);
    txt(s,560,85,"PERFORMANCE CONTROL",2,cyan);
    txt(s,1580,85,padConnected?"PAD CONNECTED":"PAD OFFLINE",1,
        padConnected?green:muted);

    rect(s,40,170,430,820,panel);
    txt(s,80,210,"LIBRARY",3,cyan);

    const char* items[6]={
        "DASHBOARD","PROFILES","UPSCALING",
        "FRAME GEN","BENCHMARK","DEBUG"
    };

    for(int i=0;i<6;i++){
        int y=270+i*100;
        if(selectedMenu==i){
            rect(s,60,y-18,385,76,focus);
            rect(s,60,y-18,6,76,cyan);
        }
        txt(s,95,y+5,items[i],2,selectedMenu==i?cyan:white);
    }

    txt(s,80,900,"DPAD NAVIGATE",1,muted);
    txt(s,80,930,"X OPEN OR APPLY",1,muted);
    txt(s,80,960,"O BACK",1,muted);

    rect(s,495,170,1385,820,{12,19,31});

    const char* tabs[6]={
        "OVERVIEW","PROFILES","UPSCALE",
        "FRAME GEN","BENCHMARK","DEBUG"
    };

    for(int i=0;i<6;i++){
        int x=520+i*220;
        txt(s,x,215,tabs[i],1,activePage==i?cyan:muted);
        if(activePage==i) rect(s,x,245,175,4,cyan);
    }

    if(activePage==0){
        txt(s,545,300,"PERFORMANCE OVERVIEW",3,white);
        rect(s,535,345,1300,205,panel);
        txt(s,580,390,"FPS MONITOR",3,cyan);
        txt(s,580,460,"WAITING FOR GAME DATA",3,white);
        txt(s,580,510,"GAME DATA NOT CONNECTED",1,muted);

        rect(s,535,585,405,300,panel);
        rect(s,960,585,405,300,panel);
        rect(s,1385,585,450,300,panel);

        txt(s,575,630,"ACTIVE PROFILE",2,cyan);
        txt(s,575,700,profileNames[activeProfile],2,white);
        txt(s,1000,630,"TEMPERATURE",2,cyan);
        txt(s,1000,700,"NOT AVAILABLE",2,white);
        txt(s,1425,630,"FRAME TIME",2,cyan);
        txt(s,1425,700,"NO GAME DATA",2,white);
    }
    else if(activePage==1){
        txt(s,545,300,"GAME PROFILES",3,white);
        txt(s,545,345,"CHOOSE A PRESET",1,muted);

        const char* names[3]={"PERFORMANCE","BALANCED","QUALITY"};
        const char* desc[3]={"LOW LATENCY","BALANCED PRESET","VISUAL PRESET"};

        for(int i=0;i<3;i++){
            int y=405+i*145;
            rect(s,545,y,1260,115,profileCursor==i?focus:panel);
            if(profileCursor==i) rect(s,545,y,6,115,cyan);
            txt(s,590,y+30,names[i],2,profileCursor==i?cyan:white);
            txt(s,590,y+75,desc[i],1,muted);
            if(activeProfile==i) txt(s,1500,y+45,"ACTIVE",2,green);
            else if(profileCursor==i) txt(s,1500,y+45,"PRESS X",1,white);
        }
        txt(s,545,900,"UP DOWN CHOOSE  X APPLY  O BACK",1,cyan);
    }
    else{
        const char* titles[6]={
            "DASHBOARD","PROFILES","UPSCALING",
            "FRAME GENERATION","BENCHMARK","DEBUG"
        };
        txt(s,545,300,titles[activePage],3,white);
        rect(s,545,365,1260,300,panel);

        if(activePage==2){
            txt(s,590,420,"UPSCALING MODULE",2,cyan);
            txt(s,590,500,"GRAPHICS HOOK NOT INSTALLED",2,white);
        }else if(activePage==3){
            txt(s,590,420,"FRAME GENERATION",2,cyan);
            txt(s,590,500,"GAME SPECIFIC DATA REQUIRED",2,white);
        }else if(activePage==4){
            txt(s,590,420,"PERFORMANCE BENCHMARK",2,cyan);
            txt(s,590,500,"GAME TELEMETRY UNAVAILABLE",2,white);
        }else{
            txt(s,590,420,"DEBUG INFORMATION",2,cyan);
            txt(s,590,500,padConnected?"CONTROLLER CONNECTED":"CONTROLLER DISCONNECTED",2,white);
        }
        txt(s,545,900,"O RETURN TO DASHBOARD",1,cyan);
    }

    rect(s,495,975,1385,3,cyan);
    txt(s,520,1000,"X SELECT  O BACK  DPAD NAVIGATE",1,muted);
    txt(s,1660,1000,"BUILD 0.25",1,muted);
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

                if (activePage == 1) {
                    if (pressed & ORBIS_PAD_BUTTON_UP)
                        profileCursor = (profileCursor + 2) % 3;
                    if (pressed & ORBIS_PAD_BUTTON_DOWN)
                        profileCursor = (profileCursor + 1) % 3;
                    if (pressed & ORBIS_PAD_BUTTON_CROSS)
                        activeProfile = profileCursor;
                } else {
                    if (pressed & ORBIS_PAD_BUTTON_UP)
                        selectedMenu = (selectedMenu + 5) % 6;
                    if (pressed & ORBIS_PAD_BUTTON_DOWN)
                        selectedMenu = (selectedMenu + 1) % 6;
                    if (pressed & ORBIS_PAD_BUTTON_CROSS)
                        activePage = selectedMenu;
                }

                if (pressed & ORBIS_PAD_BUTTON_CIRCLE)
                    activePage = 0;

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
