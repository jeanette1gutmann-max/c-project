/* a5a_fahrt.c -- Aufgabe 5a: Welt und U-Boot als Structs
 *
 * Das U-Boot faehrt von selbst nach rechts, ein Tastendruck gibt Schub,
 * der Wasserwiderstand bremst.
 */
#include <stdio.h>
#include <string.h>
#include <math.h>     /* floorf, braucht m beim Linken */
#include "tui.h"

#define FPS 30
#define DT (1.0f / FPS)
#define SUB_LEN 3
#define SUB_SPRITE "=o>"

#define W_MAX 400
#define H_MAX 40

#define SCHUB 4.0f
#define DRAG 2.0f
#define TEMPO_START 8.0f
#define TEMPO_MIN 2.0f
#define TEMPO_MAX 16.0f

typedef struct {
    char zellen[H_MAX][W_MAX];
    int breite;
    int hoehe;
} welt;

typedef struct {
    float x;    /* linke Zelle (Heck) */
    float y;
    float vx;   /* Zellen pro Sekunde, nach rechts */
    float vy;   /* Zellen pro Sekunde, positiv heisst nach unten */
} uboot;

/* Liest die Level-Datei pfad in w. Rueckgabe: 0 bei Erfolg, -1 bei Fehler. */
static int welt_laden(welt *w, const char *pfad)
{
    char zeile[W_MAX + 4];
    FILE *f;
    int x, y;

    f = fopen(pfad, "r");
    if (f == NULL) return -1;

    for (y = 0; y < H_MAX; y++) {
        for (x = 0; x < W_MAX; x++) {
            w->zellen[y][x] = ' ';
        }
    }
    w->breite = 0;
    w->hoehe = 0;

    while (w->hoehe < H_MAX && fgets(zeile, (int)sizeof(zeile), f) != NULL) {
        int len = (int)strlen(zeile);
        while (len > 0 && (zeile[len - 1] == '\n' || zeile[len - 1] == '\r')) {
            zeile[--len] = '\0';
        }
        if (len > W_MAX) len = W_MAX;
        for (x = 0; x < len; x++) {
            w->zellen[w->hoehe][x] = zeile[x];
        }
        if (len > w->breite) w->breite = len;
        w->hoehe++;
    }

    fclose(f);
    return (w->hoehe > 0) ? 0 : -1;
}

static char welt_at(const welt *w, int x, int y)
{
    if (y < 0) return '~';
    if (x < 0 || x >= w->breite || y >= w->hoehe) return '#';
    return w->zellen[y][x];
}

/* Frei ist alles ausser Fels und Oberflaeche. */
static int frei(const welt *w, int x, int y)
{
    int i;
    for (i = 0; i < SUB_LEN; i++) {
        char c = welt_at(w, x + i, y);
        if (c == '#' || c == '~') return 0;
    }
    return 1;
}

/* Position in Zellen: abrunden, auch bei negativen Werten richtig */
static int zelle(float v)
{
    return (int)floorf(v);
}

static void uboot_steuern(uboot *u, int key)
{
    switch (key) {
        case TUI_KEY_UP:    case 'w': u->vy -= SCHUB; break;
        case TUI_KEY_DOWN:  case 's': u->vy += SCHUB; break;
        case TUI_KEY_LEFT:  case 'a': u->vx -= 2.0f;  break;
        case TUI_KEY_RIGHT: case 'd': u->vx += 2.0f;  break;
        default: break;
    }
    if (u->vx < TEMPO_MIN) u->vx = TEMPO_MIN;
    if (u->vx > TEMPO_MAX) u->vx = TEMPO_MAX;
}

static void uboot_bewegen(uboot *u, const welt *w, float dt)
{
    float nx, ny;

    nx = u->x + u->vx * dt;                 /* waagerecht: vor dem Fels stehen bleiben */
    if (frei(w, zelle(nx), zelle(u->y))) u->x = nx;

    u->vy -= u->vy * DRAG * dt;             /* Wasserwiderstand */
    ny = u->y + u->vy * dt;                 /* senkrecht */
    if (frei(w, zelle(u->x), zelle(ny))) u->y = ny;
    else u->vy = 0.0f;
}

int main(int argc, char *argv[])
{
    const char *pfad = (argc > 1) ? argv[1] : "levels/aufgabe.txt";
    static welt w;                           /* 16 008 Byte: static, nicht auf den Stack */
    uboot u = {1.0f, 4.5f, TEMPO_START, 0.0f};
    int running = 1;
    int key;
    int x, y;
    char status[80];
    long next_frame;

    if (welt_laden(&w, pfad) != 0) {
        fprintf(stderr, "Konnte Level '%s' nicht laden.\n", pfad);
        return 1;
    }
    if (tui_init() != 0) {
        fprintf(stderr, "Fehler: Die Ausgabe ist kein Terminal.\n");
        return 1;
    }

    next_frame = tui_now_ms();
    while (running) {
        while ((key = tui_poll_key()) != TUI_KEY_NONE) {
            if (key == 'q') running = 0;
            uboot_steuern(&u, key);
        }
        uboot_bewegen(&u, &w, DT);

        int cam_x = zelle(u.x) - tui_width() / 4;
        if (cam_x > w.breite - tui_width()) cam_x = w.breite - tui_width();
        if (cam_x < 0) cam_x = 0;

        tui_clear();
        for (y = 0; y < w.hoehe; y++) {
            for (x = 0; x < tui_width() && cam_x + x < w.breite; x++) {
                char ch = w.zellen[y][cam_x + x];
                if (ch != ' ') tui_put(x, y + 1, ch, TUI_COLOR_GREEN);
            }
        }
        tui_text(zelle(u.x) - cam_x, zelle(u.y) + 1, SUB_SPRITE, TUI_COLOR_YELLOW);
        snprintf(status, sizeof(status), "x=%6.1f y=%5.1f vx=%4.1f vy=%5.1f   q: Ende",
                 u.x, u.y, u.vx, u.vy);
        tui_text(0, 0, status, TUI_COLOR_CYAN);
        tui_present();

        next_frame += 1000 / FPS;
        long now = tui_now_ms();
        if (next_frame > now) tui_sleep_ms((int)(next_frame - now));
        else next_frame = now;
    }

    tui_shutdown();
    return 0;
}
