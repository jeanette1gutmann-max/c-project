/* a2_uboot.c -- Aufgabe 2: Ein U-Boot bewegen
 *
 * Ein U-Boot =o> faehrt mit den Pfeiltasten ueber das Terminal.
 * Die Statuszeile zeigt die Position, die Schleife laeuft mit fester Bildrate.
 */
#include <stdio.h>
#include "tui.h"

#define FPS 30
#define SUB_LEN 3
#define SUB_SPRITE "=o>"

int main(void)
{
    int x = 10;          /* Position des Hecks */
    int y = 5;
    int running = 1;
    int key;
    char status[80];
    long next_frame;

    if (tui_init() != 0) {
        fprintf(stderr, "Fehler: Die Ausgabe ist kein Terminal.\n");
        return 1;
    }

    next_frame = tui_now_ms();
    while (running) {
        /* 1. Eingabe: alle anliegenden Tasten lesen */
        while ((key = tui_poll_key()) != TUI_KEY_NONE) {
            switch (key) {
                case TUI_KEY_LEFT:  x--; break;
                case TUI_KEY_RIGHT: x++; break;
                case TUI_KEY_UP:    y--; break;
                case TUI_KEY_DOWN:  y++; break;
                case 'q':
                case 'Q':           running = 0; break;
                default:            break;
            }
        }

        /* 2. Regeln: das ganze U-Boot bleibt im Bild, Zeile 0 ist die Statuszeile */
        if (x < 0) x = 0;
        if (x > tui_width() - SUB_LEN) x = tui_width() - SUB_LEN;
        if (y < 1) y = 1;
        if (y > tui_height() - 1) y = tui_height() - 1;

        /* 3. Zeichnen */
        tui_clear();
        snprintf(status, sizeof(status), "x=%3d  y=%3d   Pfeiltasten: fahren, q: Ende", x, y);
        tui_text(0, 0, status, TUI_COLOR_CYAN);
        tui_text(x, y, SUB_SPRITE, TUI_COLOR_YELLOW);
        tui_present();

        /* 4. Warten: feste Bildrate */
        next_frame += 1000 / FPS;
        long now = tui_now_ms();
        if (next_frame > now) tui_sleep_ms((int)(next_frame - now));
        else next_frame = now;          /* zu langsam gewesen: nicht nachholen */
    }

    tui_shutdown();
    return 0;
}
