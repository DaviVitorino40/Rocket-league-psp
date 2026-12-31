#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspgu.h>
#include <pspgum.h>
#include <stdio.h>

PSP_MODULE_INFO("RocketPSP", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

int exit_callback(int arg1, int arg2, void *common) {
    sceKernelExitGame();
    return 0;
}
int CallbackThread(SceSize args, void *argp) {
    int cbid = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(cbid);
    sceKernelSleepThreadCB();
    return 0;
}
int SetupCallbacks(void) {
    int thid = sceKernelCreateThread("update_thread", CallbackThread, 0x11, 0xFA0, 0, 0);
    if (thid >= 0) sceKernelStartThread(thid, 0, 0);
    return thid;
}

int main() {
    SetupCallbacks();
    sceGuInit();
    SceCtrlData pad;
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    float ballX = 240, ballY = 136;
    float ballVX = 2, ballVY = 1.5;
    float carX = 100, carY = 200;

    while (1) {
        sceCtrlReadBufferPositive(&pad, 1);
        if (pad.Buttons & PSP_CTRL_CROSS) break;
        if (pad.Buttons & PSP_CTRL_LEFT) carX -= 3;
        if (pad.Buttons & PSP_CTRL_RIGHT) carX += 3;
        if (pad.Buttons & PSP_CTRL_UP) carY -= 3;
        if (pad.Buttons & PSP_CTRL_DOWN) carY += 3;

        ballX += ballVX;
        ballY += ballVY;
        if (ballX < 0 || ballX > 480) ballVX = -ballVX;
        if (ballY < 0 || ballY > 272) ballVY = -ballVY;

        sceGuStart(GU_DIRECT, NULL);
        sceGumMatrixMode(GU_PROJECTION);
        sceGumLoadIdentity();
        sceGumOrtho(0, 480, 272, 0, -1, 1);
        sceGuClearColor(0xFF00AA00);
        sceGuClear(GU_COLOR_BUFFER_BIT);
        sceGuFinish();
        sceGuSync(0, 0);
        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }
    sceGuTerm();
    sceKernelExitGame();
    return 0;
}
