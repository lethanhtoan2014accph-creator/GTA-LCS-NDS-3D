#include <nds.h>
#include <stdio.h>
#include <math.h>

// Original placeholder scene. This is a development sandbox, not GTA LCS assets.
static float playerX = 0.0f, playerZ = 0.0f;
static float carX = 5.0f, carZ = 1.0f;
static float camYaw = 0.0f, camDist = 15.0f;
static bool inCar = false;
static bool missionStarted = false;
static int missionStep = 0;

static void vtx(int x, int y, int z) {
    glVertex3v16(inttof32(x), inttof32(y), inttof32(z));
}
static void face(int x0,int y0,int z0,int x1,int y1,int z1,
                 int x2,int y2,int z2,int x3,int y3,int z3,
                 int r,int g,int b) {
    glColor3b(r,g,b);
    glBegin(GL_QUADS);
    vtx(x0,y0,z0); vtx(x1,y1,z1); vtx(x2,y2,z2); vtx(x3,y3,z3);
    glEnd();
}
static void box(int x,int y,int z,int w,int h,int d,int c) {
    face(x,y,z,x+w,y,z,x+w,y+h,z,x,y+h,z,c,c,c);
    face(x+w,y,z,x+w,y,z+d,x+w,y+h,z+d,x+w,y+h,z,c-12,c-12,c-12);
    face(x+w,y,z+d,x,y,z+d,x,y+h,z+d,x+w,y+h,z+d,c-22,c-22,c-22);
    face(x,y,z+d,x,y,z,x,y+h,z,x,y+h,z+d,c-8,c-8,c-8);
    face(x,y+h,z,x+w,y+h,z,x+w,y+h,z+d,x,y+h,z+d,c+12,c+12,c+12);
}
static void drawScene() {
    // road and sidewalks
    face(-22,-1,-30,22,-1,-30,22,-1,30,-22,-1,30,48,48,52);
    face(-27,-1,-30,-22,-1,-30,-22,-1,30,-27,-1,30,105,105,105);
    face(22,-1,-30,27,-1,-30,27,-1,30,22,-1,30,105,105,105);
    for (int z=-28; z<28; z+=7)
        face(-1,0,z,1,0,z,1,0,z+3,-1,0,z+3,220,190,80);
    // blockout buildings
    box(-20,0,-22,8,13,9,100);
    box(-20,0,3,8,17,10,120);
    box(12,0,-23,8,15,11,112);
    box(12,0,5,8,11,9,130);
    // player and test car
    box((int)playerX,0,(int)playerZ,1,2,1,40);
    box((int)carX,0,(int)carZ,3,1,5,170);
}
int main() {
    videoSetMode(MODE_0_3D);
    videoSetModeSub(MODE_0_2D);
    consoleInit(&bottomScreen, 0, BgType_Text4bpp, BgSize_T_256x256, 31, 0, false, true);
    glInit();
    glEnable(GL_ANTIALIAS);
    glClearColor(16,24,38,31);
    glClearDepth(0x7FFF);
    glViewport(0,0,255,191);

    while (1) {
        scanKeys();
        int held = keysHeld();
        int down = keysDown();

        if (down & KEY_START) {
            playerX=0; playerZ=0; camYaw=0; camDist=15;
            inCar=false; missionStarted=false; missionStep=0;
        }
        if (down & KEY_A) inCar = !inCar;
        if (down & KEY_B) { missionStarted = !missionStarted; missionStep = missionStarted ? 1 : 0; }
        if (held & KEY_LEFT) camYaw -= 1.5f;
        if (held & KEY_RIGHT) camYaw += 1.5f;
        if (held & KEY_X) camDist += 0.15f;
        if (held & KEY_Y) camDist -= 0.15f;
        if (camDist < 7) camDist=7;
        if (camDist > 24) camDist=24;

        float a = camYaw * 0.0174532925f;
        float dx = sinf(a), dz = cosf(a);
        float *px = inCar ? &carX : &playerX;
        float *pz = inCar ? &carZ : &playerZ;
        if (held & KEY_UP) { *px += dx*0.12f; *pz += dz*0.12f; }
        if (held & KEY_DOWN) { *px -= dx*0.12f; *pz -= dz*0.12f; }

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(60.0, 256.0/192.0, 0.1, 100.0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        gluLookAt(playerX + sinf(a)*camDist, 8.0f,
                  playerZ - cosf(a)*camDist,
                  playerX, 0.0f, playerZ,
                  0.0f, 1.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        drawScene();
        glFlush();

        consoleSelect(&bottomScreen);
        consoleClear();
        iprintf("GTA LCS NDS - DEV SANDBOX\n");
        iprintf("-------------------------\n");
        iprintf("D-PAD: move | LEFT/RIGHT: camera\n");
        iprintf("A: enter/exit test car\n");
        iprintf("B: mission state | X/Y: zoom\n");
        iprintf("START: reset\n\n");
        iprintf("Mode: %s\n", inCar ? "TEST VEHICLE" : "ON FOOT");
        iprintf("Mission: %s  step:%d\n",
                missionStarted ? "ACTIVE" : "INACTIVE", missionStep);
        iprintf("\nPlaceholder geometry only.\n");
        iprintf("No original GTA assets included.\n");
        swiWaitForVBlank();
    }
    return 0;
}
