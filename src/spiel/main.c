/* main.c -- Aufgabe 6: Spielschleife, Tasten und Zeichnen
 *
 * Nur diese Datei kennt das Terminal (tui). Welt, U-Boot und Regeln
 * stehen in den Modulen welt, uboot und spiel.
 */
#include <stdio.h>
#include "tui.h"
#include "spiel.h"

#define FPS 30
#define DT (1.0f / FPS)

/* Uebersetzt Tasten in Befehle an das Spiel. Rueckgabe 0, wenn beendet werden soll. */
static int eingabe_verarbeiten(spiel *s)
{
    int key;
    int running = 1;
    while ((key = tui_poll_key()) != TUI_KEY_NONE) {
        if (key == 'q') running = 0;
        if (key == 'r') spiel_neustart(s);
        if (s->st != LAEUFT) continue;    /* nach Spielende nicht mehr steuerbar */
        switch (key) {
            case TUI_KEY_UP:    case 'w': uboot_tauchen(&s->u, -1); break;
            case TUI_KEY_DOWN:  case 's': uboot_tauchen(&s->u, +1); break;
            case TUI_KEY_LEFT:  case 'a': uboot_tempo(&s->u, -1);   break;
            case TUI_KEY_RIGHT: case 'd': uboot_tempo(&s->u, +1);   break;
            default: break;
        }
    }
    return running;
}

/* Erste sichtbare Weltspalte: U-Boot im linken Viertel, nicht ueber die Welt hinaus */
static int kamera_x(const spiel *s)
{
    int cam_x = uboot_zelle(s->u.x) - tui_width() / 4;
    if (cam_x > s->w.breite - tui_width()) cam_x = s->w.breite - tui_width();
    if (cam_x < 0) cam_x = 0;
    return cam_x;
}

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

static void welt_zeichnen(const welt *w, int cam_x)
{
    int x, y;
    for (y = 0; y < w->hoehe; y++) {
        for (x = 0; x < tui_width() && cam_x + x < w->breite; x++) {
            char ch = w->zellen[y][cam_x + x];
            if (ch != ' ') tui_put(x, y + 1, ch, farbe(ch));
        }
    }
}

static void spiel_zeichnen(const spiel *s)
{
    char zeile[120];
    int cam_x = kamera_x(s);

    tui_clear();
    tui_text(0, 0, "Pfeile/WASD: steuern   r: Neustart   q: Ende", TUI_COLOR_DEFAULT);
    welt_zeichnen(&s->w, cam_x);
    tui_text(uboot_zelle(s->u.x) - cam_x, uboot_zelle(s->u.y) + 1, SUB_SPRITE,
             s->st == VERLOREN ? TUI_COLOR_RED : TUI_COLOR_YELLOW);
    snprintf(zeile, sizeof(zeile), "Perlen: %d/%d   %s", s->perlen, s->perlen_gesamt,
             s->st == GEWONNEN ? "Hafen erreicht! r fuer neue Fahrt"
             : s->st == VERLOREN ? "Rumms. r fuer neue Fahrt" : "");
    tui_text(0, s->w.hoehe + 1, zeile, TUI_COLOR_CYAN);
    tui_present();
}

static void warten(long *next_frame)
{
    *next_frame += 1000 / FPS;
    long now = tui_now_ms();
    if (*next_frame > now) tui_sleep_ms((int)(*next_frame - now));
    else *next_frame = now;
}

int main(int argc, char *argv[])
{
    const char *pfad = (argc > 1) ? argv[1] : "levels/aufgabe.txt";
    static spiel s;
    long next_frame;

    if (spiel_laden(&s, pfad) != 0) {
        fprintf(stderr, "Konnte Level '%s' nicht laden.\n", pfad);
        return 1;
    }
    if (tui_init() != 0) {
        fprintf(stderr, "Fehler: Die Ausgabe ist kein Terminal.\n");
        return 1;
    }

    next_frame = tui_now_ms();
    while (eingabe_verarbeiten(&s)) {
        spiel_schritt(&s, DT);
        spiel_zeichnen(&s);
        warten(&next_frame);
    }

    tui_shutdown();
    printf("Perlen: %d von %d\n", s.perlen, s.perlen_gesamt);
    return 0;
}
