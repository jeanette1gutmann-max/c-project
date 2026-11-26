/* a3_welt.c -- Aufgabe 3: Die Unterwasserwelt
 *
 * Das U-Boot faehrt in einer Welt aus Fels # und Oberflaeche ~,
 * die in einem 2D-Array liegt, und kann nicht hindurchfahren.
 */
#include <stdio.h>
#include <string.h>
#include "tui.h"

#define FPS 30
#define SUB_LEN 3
#define SUB_SPRITE "=o>"

#define W 60
#define H 10

static const char *const level[H] = {
    "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~",
    "                    ###               ######               #",
    "                    ###                ####                #",
    "                     #                  ##                 #",
    "                                                           #",
    "                                                  ###      #",
    "            ###                                  #####     #",
    "           #####         ###                    #######    #",
    "   ###    #######       #####         ####     #########   #",
    "############################################################"
};

/* static ausserhalb von main: liegt im BSS, nicht auf dem Stack */
static char welt[H][W];

/* Kopiert level Zeichen fuer Zeichen in welt. Kuerzere Zeilen werden mit ' ' aufgefuellt. */
static void welt_laden(void)
{
    int x, y;
    for (y = 0; y < H; y++) {
        int len = (int)strlen(level[y]);
        for (x = 0; x < W; x++) {
            welt[y][x] = (x < len) ? level[y][x] : ' ';
        }
    }
}

/* Einziger Zugriff auf die Welt, prueft die Grenzen. */
static char welt_at(int x, int y)
{
    if (y < 0) return '~';                          /* oberhalb: Oberflaeche */
    if (x < 0 || x >= W || y >= H) return '#';      /* sonst ringsum Fels    */
    return welt[y][x];
}

/* 1, wenn alle drei Zellen des U-Boots Wasser sind. */
static int frei(int x, int y)
{
    int i;
    for (i = 0; i < SUB_LEN; i++) {
        if (welt_at(x + i, y) != ' ') return 0;
    }
    return 1;
}

int main(void)
{
    int px = 2;          /* Position des Hecks in Weltkoordinaten */
    int py = 4;
    int running = 1;
    int key;
    int x, y;
    char status[80];
    long next_frame;

    welt_laden();

    if (tui_init() != 0) {
        fprintf(stderr, "Fehler: Die Ausgabe ist kein Terminal.\n");
        return 1;
    }

    next_frame = tui_now_ms();
    while (running) {
        /* 1. Eingabe: erst die neue Position ausrechnen, dann pruefen */
        while ((key = tui_poll_key()) != TUI_KEY_NONE) {
            int nx = px;
            int ny = py;
            switch (key) {
                case TUI_KEY_LEFT:  nx--; break;
                case TUI_KEY_RIGHT: nx++; break;
                case TUI_KEY_UP:    ny--; break;
                case TUI_KEY_DOWN:  ny++; break;
                case 'q':
                case 'Q':           running = 0; break;
                default:            break;
            }
            /* 2. Regeln: nur ins Wasser fahren */
            if (frei(nx, ny)) {
                px = nx;
                py = ny;
            }
        }

        /* 3. Zeichnen: Welt ab Zeile 1, Zeile 0 ist die Statuszeile */
        tui_clear();
        for (y = 0; y < H; y++) {
            for (x = 0; x < W; x++) {
                char ch = welt[y][x];
                if (ch == '#') tui_put(x, y + 1, ch, TUI_COLOR_GREEN);
                else if (ch == '~') tui_put(x, y + 1, ch, TUI_COLOR_CYAN);
            }
        }
        snprintf(status, sizeof(status), "x=%3d  y=%3d   q: Ende", px, py);
        tui_text(0, 0, status, TUI_COLOR_CYAN);
        tui_text(px, py + 1, SUB_SPRITE, TUI_COLOR_YELLOW);
        tui_present();

        /* 4. Warten */
        next_frame += 1000 / FPS;
        long now = tui_now_ms();
        if (next_frame > now) tui_sleep_ms((int)(next_frame - now));
        else next_frame = now;
    }

    tui_shutdown();
    return 0;
}
