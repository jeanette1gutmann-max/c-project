/* a5b_spiel.c -- Aufgabe 5b (Hausaufgabe): Minen, Perlen, Hafen
 *
 * Fels und Minen beenden die Fahrt, Perlen werden eingesammelt,
 * der Hafen F ist das Ziel, r startet neu.
 */
#include <stdio.h>
#include <string.h>
#include <math.h>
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
    float x;
    float y;
    float vx;
    float vy;
} uboot;

typedef enum { LAEUFT, VERLOREN, GEWONNEN } status;

typedef struct {
    welt start;          /* die Welt beim Laden, fuer den Neustart */
    welt w;              /* die Welt waehrend der Fahrt, Perlen verschwinden */
    uboot u;
    int perlen;          /* eingesammelt */
    int perlen_gesamt;   /* im Level vorhanden */
    status st;
} spiel;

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

/* Zaehlt alle Perlen '*' in einer Welt. Liest nur: const-Pointer. */
static int perlen_zaehlen(const welt *w)
{
    int x, y, n = 0;
    for (y = 0; y < w->hoehe; y++) {
        for (x = 0; x < w->breite; x++) {
            if (w->zellen[y][x] == '*') n++;
        }
    }
    return n;
}

/* Setzt alles auf den Anfang. Die Perlen kommen durch die Struct-Kopie zurueck. */
static void spiel_neustart(spiel *s)
{
    s->w = s->start;                               /* ganze Welt kopieren */
    s->u = (uboot){1.0f, 4.5f, TEMPO_START, 0.0f}; /* x, y, vx, vy        */
    s->perlen = 0;
    s->st = LAEUFT;
}

/* Ein Zeitschritt: Physik und Regeln */
static void spiel_schritt(spiel *s, float dt)
{
    uboot *u = &s->u;        /* Abkuerzung: u zeigt in das Struct s hinein */
    float ny;
    int i, an_oberflaeche = 0;

    if (s->st != LAEUFT) return;          /* nach Spielende nichts mehr rechnen */

    /* a) waagerecht: ohne Pruefung weiterfahren */
    u->x += u->vx * dt;

    /* b) senkrecht: Widerstand wie in 5a, nur die Oberflaeche haelt auf */
    u->vy -= u->vy * DRAG * dt;
    ny = u->y + u->vy * dt;
    for (i = 0; i < SUB_LEN; i++) {
        if (welt_at(&s->w, zelle(u->x) + i, zelle(ny)) == '~') an_oberflaeche = 1;
    }
    if (an_oberflaeche) u->vy = 0.0f;
    else u->y = ny;

    /* c) Regeln fuer jede der drei Zellen des U-Boots */
    for (i = 0; i < SUB_LEN; i++) {
        int cx = zelle(u->x) + i;
        int cy = zelle(u->y);
        char hier = welt_at(&s->w, cx, cy);
        if (hier == '#' || hier == 'M') {
            s->st = VERLOREN;
        } else if (hier == '*') {
            s->w.zellen[cy][cx] = ' ';    /* in w loeschen, nicht in start */
            s->perlen++;
        } else if (hier == 'F' && s->st == LAEUFT) {
            s->st = GEWONNEN;
        }
    }
}

/* Jedes Zeichen der Welt in seiner Farbe */
static tui_color farbe(char ch)
{
    switch (ch) {
        case '#': return TUI_COLOR_GREEN;
        case '~': return TUI_COLOR_CYAN;
        case '*': return TUI_COLOR_WHITE;
        case 'M': return TUI_COLOR_RED;
        case 'F': return TUI_COLOR_MAGENTA;
        default:  return TUI_COLOR_DEFAULT;
    }
}

int main(int argc, char *argv[])
{
    const char *pfad = (argc > 1) ? argv[1] : "levels/aufgabe.txt";
    static spiel s;          /* zwei Welten: static, nicht auf den Stack */
    int running = 1;
    int key;
    int x, y;
    char zeile[120];
    long next_frame;

    if (welt_laden(&s.start, pfad) != 0) {
        fprintf(stderr, "Konnte Level '%s' nicht laden.\n", pfad);
        return 1;
    }
    s.perlen_gesamt = perlen_zaehlen(&s.start);
    spiel_neustart(&s);

    if (tui_init() != 0) {
        fprintf(stderr, "Fehler: Die Ausgabe ist kein Terminal.\n");
        return 1;
    }

    next_frame = tui_now_ms();
    while (running) {
        while ((key = tui_poll_key()) != TUI_KEY_NONE) {
            if (key == 'q') running = 0;
            if (key == 'r') spiel_neustart(&s);
            if (s.st == LAEUFT) uboot_steuern(&s.u, key);
        }
        spiel_schritt(&s, DT);

        int cam_x = zelle(s.u.x) - tui_width() / 4;
        if (cam_x > s.w.breite - tui_width()) cam_x = s.w.breite - tui_width();
        if (cam_x < 0) cam_x = 0;

        tui_clear();
        for (y = 0; y < s.w.hoehe; y++) {
            for (x = 0; x < tui_width() && cam_x + x < s.w.breite; x++) {
                char ch = s.w.zellen[y][cam_x + x];
                if (ch != ' ') tui_put(x, y + 1, ch, farbe(ch));
            }
        }
        tui_text(zelle(s.u.x) - cam_x, zelle(s.u.y) + 1, SUB_SPRITE,
                 s.st == VERLOREN ? TUI_COLOR_RED : TUI_COLOR_YELLOW);

        snprintf(zeile, sizeof(zeile), "Perlen: %d/%d   %s", s.perlen, s.perlen_gesamt,
                 s.st == GEWONNEN ? "Hafen erreicht! r fuer neue Fahrt"
                 : s.st == VERLOREN ? "Rumms. r fuer neue Fahrt" : "");
        tui_text(0, s.w.hoehe + 1, zeile, TUI_COLOR_CYAN);   /* eine Zeile unter der Welt */
        tui_text(0, 0, "Pfeile/WASD: steuern   r: Neustart   q: Ende", TUI_COLOR_DEFAULT);
        tui_present();

        next_frame += 1000 / FPS;
        long now = tui_now_ms();
        if (next_frame > now) tui_sleep_ms((int)(next_frame - now));
        else next_frame = now;
    }

    tui_shutdown();
    printf("Perlen: %d von %d\n", s.perlen, s.perlen_gesamt);
    return 0;
}
