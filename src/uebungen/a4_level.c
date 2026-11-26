/* a4_level.c -- Aufgabe 4: Das Level aus einer Datei
 *
 * Das Level steht in einer Textdatei, deren Name auf der Kommandozeile
 * uebergeben wird. welt_laden liefert Breite und Hoehe ueber Pointer.
 * Die Welt ist breiter als das Terminal, eine Kamera folgt dem U-Boot.
 */
#include <stdio.h>    /* FILE, fopen, fgets, fclose, fprintf, snprintf */
#include <string.h>   /* strlen */
#include "tui.h"

#define FPS 30
#define SUB_LEN 3
#define SUB_SPRITE "=o>"

#define W_MAX 400
#define H_MAX 40

static char welt[H_MAX][W_MAX];   /* static: 16 000 Byte, nicht auf dem Stack */

/* Liest die Level-Datei pfad in welt.
 * Breite und Hoehe werden ueber die Pointer breite und hoehe zurueckgegeben.
 * Rueckgabe: 0 bei Erfolg, -1 bei Fehler. */
static int welt_laden(const char *pfad, int *breite, int *hoehe)
{
    char zeile[W_MAX + 4];   /* Platz fuer Zeilenende und '\0' */
    FILE *f;
    int x, y;

    /* a) Datei oeffnen, Fehler pruefen */
    f = fopen(pfad, "r");
    if (f == NULL) return -1;

    /* b) welt mit ' ' fuellen, *breite und *hoehe auf 0 setzen */
    for (y = 0; y < H_MAX; y++) {
        for (x = 0; x < W_MAX; x++) {
            welt[y][x] = ' ';
        }
    }
    *breite = 0;
    *hoehe = 0;

    /* c) Zeile fuer Zeile lesen und in welt kopieren */
    while (*hoehe < H_MAX && fgets(zeile, (int)sizeof(zeile), f) != NULL) {
        int len = (int)strlen(zeile);

        /* fgets liefert das Zeilenende mit: "  ###\n" oder unter Windows "  ###\r\n" */
        while (len > 0 && (zeile[len - 1] == '\n' || zeile[len - 1] == '\r')) {
            zeile[--len] = '\0';
        }
        if (len > W_MAX) len = W_MAX;

        for (x = 0; x < len; x++) {
            welt[*hoehe][x] = zeile[x];
        }
        if (len > *breite) *breite = len;

        (*hoehe)++;               /* Klammern noetig: *hoehe++ wuerde den Pointer erhoehen */
    }

    /* d) Datei schliessen */
    fclose(f);

    return (*hoehe > 0) ? 0 : -1;
}

static char welt_at(int x, int y, int breite, int hoehe)
{
    if (y < 0) return '~';
    if (x < 0 || x >= breite || y >= hoehe) return '#';
    return welt[y][x];
}

/* Frei ist alles ausser Fels und Oberflaeche. */
static int frei(int x, int y, int breite, int hoehe)
{
    int i;
    for (i = 0; i < SUB_LEN; i++) {
        char c = welt_at(x + i, y, breite, hoehe);
        if (c == '#' || c == '~') return 0;
    }
    return 1;
}

int main(int argc, char *argv[])
{
    const char *pfad = (argc > 1) ? argv[1] : "levels/aufgabe.txt";
    int breite, hoehe;          /* werden von welt_laden gefuellt */
    int px = 2;
    int py = 4;
    int running = 1;
    int key;
    int x, y;
    char status[80];
    long next_frame;

    /* Laden VOR tui_init, damit eine Fehlermeldung lesbar bleibt */
    if (welt_laden(pfad, &breite, &hoehe) != 0) {
        fprintf(stderr, "Konnte Level '%s' nicht laden.\n", pfad);
        return 1;
    }
    if (tui_init() != 0) {
        fprintf(stderr, "Fehler: Die Ausgabe ist kein Terminal.\n");
        return 1;
    }

    next_frame = tui_now_ms();
    while (running) {
        /* 1. Eingabe */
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
            /* 2. Regeln */
            if (frei(nx, ny, breite, hoehe)) {
                px = nx;
                py = ny;
            }
        }

        /* Kamera: U-Boot im linken Viertel, nicht ueber die Welt hinaus */
        int cam_x = px - tui_width() / 4;
        if (cam_x > breite - tui_width()) cam_x = breite - tui_width();
        if (cam_x < 0) cam_x = 0;

        /* 3. Zeichnen */
        tui_clear();
        for (y = 0; y < hoehe; y++) {
            for (x = 0; x < tui_width() && cam_x + x < breite; x++) {
                char ch = welt[y][cam_x + x];
                if (ch != ' ') tui_put(x, y + 1, ch, TUI_COLOR_GREEN);
            }
        }
        tui_text(px - cam_x, py + 1, SUB_SPRITE, TUI_COLOR_YELLOW);
        snprintf(status, sizeof(status), "%s  %dx%d  x=%3d y=%3d  q: Ende",
                 pfad, breite, hoehe, px, py);
        tui_text(0, 0, status, TUI_COLOR_CYAN);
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
