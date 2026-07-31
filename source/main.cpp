#include <3ds.h>
#include <stdio.h>

int main(int argc, char* argv[]) {
    // Start het scherm van de 3DS op
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);

    // Laat een simpele tekst zien
    printf("=== Test App ===\n\n");
    printf("Als je dit ziet, werkt de robot!\n");
    printf("Druk op START om af te sluiten.\n");

    // Blijf de app herhalen totdat je op START drukt
    while (aptMainLoop()) {
        hidScanInput();
        u32 kDown = hidKeysDown();

        if (kDown & KEY_START) break;

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    // Sluit de app netjes af
    gfxExit();
    return 0;
}
