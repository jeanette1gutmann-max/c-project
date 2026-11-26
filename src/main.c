#include <stdio.h>
#include "konfig.h"

int main(int argc, char *argv[]) {

#ifdef DEBUG
    /* nur mit -DDEBUG uebersetzt, siehe "Bedingte Uebersetzung" in Konzept 1 */
    printf("[%s:%d] %d Argumente, U-Boot %s, %d FPS\n",
           __FILE__, __LINE__, argc, SUB_SPRITE, FPS);
#endif

    //Ausgabe aller Argumente auf der Konsole
    for(int i = 0; i < argc; i++) {
        printf("Argument %d: %s\n", i, argv[i]);
    }

    return 0;
}
