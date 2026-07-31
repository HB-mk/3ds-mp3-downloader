#include <3ds.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void downloadMP3(const char* url) {
    Result ret = 0;
    httpcContext context;
    u32 status_code = 0;
    u32 inhoud_grootte = 0;
    u8* buffer = NULL;

    printf("\n[NETWERK] Verbinden met internet...\n");
    
    ret = httpcOpenContext(&context, HTTPC_METHOD_GET, url, 1);
    if (ret != 0) {
        printf("Fout: Kon geen verbinding maken (Code: %08lX)\n", ret);
        return;
    }

    ret = httpcBeginRequest(&context);
    if (ret != 0) {
        printf("Fout bij starten verzoek.\n");
        httpcCloseContext(&context);
        return;
    }

    ret = httpcGetResponseStatusCode(&context, &status_code);
    if (ret != 0 || status_code != 200) {
        printf("Website fout! HTTP Status: %ld\n", status_code);
        httpcCloseContext(&context);
        return;
    }

    ret = httpcGetDownloadSizeState(&context, NULL, &inhoud_grootte);
    if (ret != 0) {
        printf("Kon bestandsgrootte niet bepalen.\n");
        httpcCloseContext(&context);
        return;
    }

    printf("Bestand gevonden! Grootte: %ld bytes\n", inhoud_grootte);
    printf("Downloaden gestart...\n");

    buffer = (u8*)malloc(inhoud_grootte);
    if (buffer == NULL) {
        printf("Fout: Te weinig 3DS-geheugen vrij!\n");
        httpcCloseContext(&context);
        return;
    }

    ret = httpcDownloadData(&context, buffer, inhoud_grootte, NULL);
    if (ret != 0) {
        printf("Download afgebroken tijdens overdracht.\n");
        free(buffer);
        httpcCloseContext(&context);
        return;
    }

    FILE* bestand = fopen("sdmc:/3ds/muziek.mp3", "wb");
    if (bestand != NULL) {
        fwrite(buffer, 1, inhoud_grootte, bestand);
        fclose(bestand);
        printf("\n[SUCCES] Opgeslagen als: /3ds/muziek.mp3!\n");
    } else {
        printf("Fout: Kon niet naar SD-kaart schrijven.\n");
    }

    free(buffer);
    httpcCloseContext(&context);
}

void startQRScanner() {
    printf("\n[CAMERA] Richt op de QR-code.\n");
    printf("Druk op B om te stoppen.\n");
    printf("(Volledige QR-decoder vereist extra libraries)\n");
    
    while (aptMainLoop()) {
        hidScanInput();
        u32 kDown = hidKeysDown();
        if (kDown & KEY_B) {
            printf("Scannen geannuleerd.\n");
            break;
        }
        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }
}

void startToetsenbord() {
    static SwkbdState swkbd;
    char ingevoerde_url[1024] = {0};

    swkbdInit(&swkbd, SWKBD_TYPE_NORMAL, 2, -1);
    swkbdSetHintText(&swkbd, "Typ de MP3 URL hier...");
    swkbdInputText(&swkbd, ingevoerde_url, sizeof(ingevoerde_url));
    
    if (strlen(ingevoerde_url) > 0) {
        downloadMP3(ingevoerde_url);
    } else {
        printf("Geen URL ingevoerd.\n");
    }
}

int main(int argc, char* argv[]) {
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);
    httpcInit(0);

    printf("=== 3DS MP3 Downloader ===\n\n");
    printf("Druk op (A) voor Website URL typen\n");
    printf("Druk op (B) voor QR-Code scannen\n");
    printf("Druk op (START) om af te sluiten\n\n");

    while (aptMainLoop()) {
        hidScanInput();
        u32 kDown = hidKeysDown();

        if (kDown & KEY_A) {
            startToetsenbord();
            printf("\nOpnieuw kiezen? Druk op A of B.\n");
        }
        if (kDown & KEY_B) {
            startQRScanner();
            printf("\nOpnieuw kiezen? Druk op A of B.\n");
        }
        if (kDown & KEY_START) break;

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    httpcExit();
    gfxExit();
    return 0;
}
