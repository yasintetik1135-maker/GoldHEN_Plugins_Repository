#include <cstdio>
#include <sstream>
#include <cstring>
#include <orbis/libkernel.h>
#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include "graphics.h"

std::stringstream debugLogStream;
static int selectedProfile = 1;
static int selectedMenu = 0;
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
    Color bg={7,11,20}, panel={16,24,39}, panel2={22,34,53};
    Color cyan={0,220,220}, white={235,244,255};
    Color muted={115,140,165}, green={50,220,145};
    Color dark={9,17,28}, selected={15,57,69};

    rect(s,0,0,1920,1080,bg);
    rect(s,0,0,1920,7,cyan);

    // HEADER
    rect(s,45,35,1830,105,panel);
    txt(s,85,60,"TURBOSCALE",5,white);
    txt(s,600,83,"PS4 PERFORMANCE CENTER",2,cyan);
    txt(s,1510,83,padConnected?"PAD CONNECTED":"PAD DISCONNECTED",2,
        padConnected?green:muted);

    // SIDEBAR
    rect(s,45,165,330,850,panel);
    txt(s,85,205,"NAVIGATION",2,muted);

    const char* menu[4]={"DASHBOARD","PROFILES","MONITOR","FRAME TOOLS"};
    for(int i=0;i<4;i++){
        int y=255+i*105;
        if(selectedMenu==i){
            rect(s,65,y-15,290,75,selected);
            rect(s,65,y-15,5,75,cyan);
        }
        txt(s,95,y+10,menu[i],2,selectedMenu==i?cyan:white);
    }

    txt(s,85,920,"DPAD TO NAVIGATE",1,muted);
    txt(s,85,950,"CIRCLE TO HOME",1,muted);

    // MAIN CONTENT
    rect(s,405,165,1470,850,dark);

    if(selectedMenu==0){
        txt(s,455,205,"PERFORMANCE OVERVIEW",3,white);
        txt(s,455,255,"LIVE CONSOLE STATUS",2,muted);

        rect(s,455,315,1370,220,panel);
        txt(s,500,355,"FPS MONITOR",3,cyan);
        txt(s,500,430,"WAITING FOR GAME DATA",3,white);
        txt(s,500,485,"GAME TELEMETRY NOT CONNECTED",2,muted);
        rect(s,1450,365,300,90,selected);
        txt(s,1510,395,"READY",3,green);

        rect(s,455,575,420,350,panel);
        rect(s,900,575,420,350,panel);
        rect(s,1345,575,480,350,panel);

        txt(s,495,620,"ACTIVE PROFILE",2,cyan);
        txt(s,495,700,profileNames[selectedProfile],3,white);
        txt(s,495,770,"DISPLAY PRESET",2,muted);

        txt(s,940,620,"TEMPERATURE",2,cyan);
        txt(s,940,700,"NOT AVAILABLE",2,white);
        txt(s,940,770,"SENSOR NOT CONNECTED",1,muted);

        txt(s,1385,620,"FRAME TIME",2,cyan);
        txt(s,1385,700,"NO GAME DATA",2,white);
        txt(s,1385,770,"WAITING FOR TELEMETRY",1,muted);
    }
    else if(selectedMenu==1){
        txt(s,455,205,"GAME PROFILES",3,white);
        txt(s,455,255,"SELECT A DISPLAY PRESET",2,muted);

        const char* names[3]={"PERFORMANCE","BALANCED","QUALITY"};
        const char* desc[3]={"LOW LATENCY","EVERYDAY USE","VISUAL QUALITY"};
        for(int i=0;i<3;i++){
            int x=455+i*455;
            Color c=selectedProfile==i?selected:panel;
            rect(s,x,340,410,430,c);
            if(selectedProfile==i) rect(s,x,340,410,6,cyan);
            txt(s,x+35,395,names[i],2,selectedProfile==i?cyan:white);
            txt(s,x+35,485,desc[i],2,muted);
            if(selectedProfile==i) txt(s,x+35,680,"SELECTED",2,green);
        }
        txt(s,455,850,"LEFT RIGHT TO CHANGE PROFILE",2,cyan);
        txt(s,455,900,"PRESETS ARE DISPLAY ONLY IN THIS BUILD",1,muted);
    }
    else if(selectedMenu==2){
        txt(s,455,205,"SYSTEM MONITOR",3,white);
        txt(s,455,255,"HARDWARE TELEMETRY",2,muted);

        const char* labels[3]={"FPS","FRAME TIME","TEMPERATURE"};
        for(int i=0;i<3;i++){
            int y=330+i*190;
            rect(s,455,y,1370,145,panel);
            txt(s,500,y+35,labels[i],2,cyan);
            txt(s,1100,y+45,"NOT AVAILABLE",2,white);
        }
        txt(s,455,950,"GAME PROCESS DATA IS NOT CONNECTED",1,muted);
    }
    else{
        txt(s,455,205,"FRAME TOOLS",3,white);
        txt(s,455,255,"EXPERIMENTAL FEATURES",2,muted);

        rect(s,455,330,650,260,panel);
        rect(s,1150,330,675,260,panel);
        txt(s,500,385,"UPSCALING",3,cyan);
        txt(s,500,475,"NOT IMPLEMENTED",2,white);
        txt(s,1195,385,"FRAME GENERATION",2,cyan);
        txt(s,1195,475,"NOT IMPLEMENTED",2,white);

        txt(s,455,700,"NO GRAPHICS HOOK IS ACTIVE",2,muted);
        txt(s,455,755,"THESE FEATURES ARE NOT ENABLED",2,muted);
    }

    rect(s,405,985,1470,3,cyan);
    txt(s,430,1005,"TURBOSCALE",1,muted);
    txt(s,1550,1005,"BUILD 0.24",1,muted);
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
                if (pressed & ORBIS_PAD_BUTTON_UP)
                    selectedMenu = (selectedMenu + 3) % 4;
                if (pressed & ORBIS_PAD_BUTTON_DOWN)
                    selectedMenu = (selectedMenu + 1) % 4;
                if (selectedMenu == 1) {
                    if (pressed & ORBIS_PAD_BUTTON_LEFT)
                        selectedProfile = (selectedProfile + 2) % 3;
                    if (pressed & ORBIS_PAD_BUTTON_RIGHT)
                        selectedProfile = (selectedProfile + 1) % 3;
                }
                if (pressed & ORBIS_PAD_BUTTON_CIRCLE)
                    selectedMenu = 0;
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
