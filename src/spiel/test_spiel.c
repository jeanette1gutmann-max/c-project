/* test_spiel.c -- Aufgabe 6: Tests ohne Bildschirm
 *
 * Linkt nur uboot_logik, nicht tui. Baut kleine Welten von Hand und
 * prueft Physik und Regeln. Rueckgabe: Anzahl der Fehler (0 = alles ok).
 */
#include <stdio.h>
#include "welt.h"
#include "uboot.h"
#include "spiel.h"

#define DT (1.0f / 30)

static int pruefe(const char *name, int ok)
{
    printf("%-40s %s\n", name, ok ? "ok" : "FEHLER");
    return ok ? 0 : 1;
}

/* Kleine Welt 30 x 8: oben Oberflaeche, unten Fels, dazwischen Wasser */
static void testwelt(welt *w)
{
    int x, y;
    w->breite = 30;
    w->hoehe = 8;
    for (y = 0; y < w->hoehe; y++) {
        for (x = 0; x < w->breite; x++) {
            char c = ' ';
            if (y == 0) c = '~';
            if (y == w->hoehe - 1) c = '#';
            w->zellen[y][x] = c;
        }
    }
}

static void schritte(uboot *u, const welt *w, int n)
{
    int i;
    for (i = 0; i < n; i++) uboot_bewegen(u, w, DT);
}

int main(void)
{
    static welt w;
    static spiel s;
    uboot u;
    int fehler = 0;
    int i;

    /* ---- Modul uboot ---- */
    testwelt(&w);
    uboot_start(&u, 1.0f, 3.5f);
    schritte(&u, &w, 30);
    fehler += pruefe("U-Boot faehrt von selbst", u.x > 5.0f);

    testwelt(&w);
    uboot_start(&u, 1.0f, 1.5f);
    for (i = 0; i < 5; i++) uboot_tauchen(&u, -1);
    schritte(&u, &w, 60);
    fehler += pruefe("Oberflaeche haelt das U-Boot", uboot_zelle(u.y) >= 1);

    testwelt(&w);
    uboot_start(&u, 1.0f, 3.5f);
    uboot_tauchen(&u, +1);
    schritte(&u, &w, 120);
    fehler += pruefe("Wasserwiderstand bremst", u.vy < 0.1f && u.vy > -0.1f);

    testwelt(&w);
    welt_setzen(&w, 10, 3, '#');
    uboot_start(&u, 1.0f, 3.5f);
    schritte(&u, &w, 90);
    fehler += pruefe("Fels haelt das U-Boot auf", uboot_zelle(u.x) + SUB_LEN <= 10);

    uboot_start(&u, 0.0f, 0.0f);
    for (i = 0; i < 20; i++) uboot_tempo(&u, +1);
    fehler += pruefe("Tempo ist nach oben begrenzt", u.vx <= 16.0f);

    fehler += pruefe("uboot_zelle rundet negativ ab", uboot_zelle(-0.5f) == -1);

    /* ---- Modul welt ---- */
    testwelt(&w);
    fehler += pruefe("welt_at oberhalb ist Oberflaeche", welt_at(&w, 3, -1) == '~');
    fehler += pruefe("welt_at ausserhalb ist Fels", welt_at(&w, 99, 3) == '#');

    /* ---- Modul spiel ---- */
    testwelt(&w);
    welt_setzen(&w, 6, 4, '*');
    spiel_init(&s, &w);                    /* U-Boot startet bei (1, 4.5) */
    for (i = 0; i < 30; i++) spiel_schritt(&s, DT);
    fehler += pruefe("Perle wird eingesammelt",
                     s.perlen == 1 && welt_at(&s.w, 6, 4) == ' ' && s.st == LAEUFT);

    spiel_neustart(&s);
    fehler += pruefe("Neustart bringt die Perle zurueck",
                     s.perlen == 0 && welt_at(&s.w, 6, 4) == '*');

    testwelt(&w);
    welt_setzen(&w, 8, 4, '#');
    spiel_init(&s, &w);
    for (i = 0; i < 60; i++) spiel_schritt(&s, DT);
    fehler += pruefe("Fels beendet die Fahrt", s.st == VERLOREN);

    testwelt(&w);
    welt_setzen(&w, 8, 4, 'M');
    spiel_init(&s, &w);
    for (i = 0; i < 60; i++) spiel_schritt(&s, DT);
    fehler += pruefe("Mine beendet die Fahrt", s.st == VERLOREN);

    testwelt(&w);
    welt_setzen(&w, 8, 4, 'F');
    spiel_init(&s, &w);
    for (i = 0; i < 60; i++) spiel_schritt(&s, DT);
    fehler += pruefe("Hafen gewinnt das Spiel", s.st == GEWONNEN);

    printf("\n%d Fehler\n", fehler);
    return fehler;
}
