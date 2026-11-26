/* spiel.c -- Modul spiel */
#include "spiel.h"

#define DRAG 2.0f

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

void spiel_init(spiel *s, const welt *start)
{
    s->start = *start;                    /* Struct-Kopie */
    s->perlen_gesamt = perlen_zaehlen(&s->start);
    spiel_neustart(s);
}

int spiel_laden(spiel *s, const char *pfad)
{
    if (welt_laden(&s->start, pfad) != 0) return -1;
    s->perlen_gesamt = perlen_zaehlen(&s->start);
    spiel_neustart(s);
    return 0;
}

void spiel_neustart(spiel *s)
{
    s->w = s->start;                      /* ganze Welt kopieren: Perlen sind wieder da */
    uboot_start(&s->u, 1.0f, 4.5f);
    s->perlen = 0;
    s->st = LAEUFT;
}

void spiel_schritt(spiel *s, float dt)
{
    uboot *u = &s->u;
    float ny;
    int i, an_oberflaeche = 0;

    if (s->st != LAEUFT) return;

    /* a) waagerecht: ohne Pruefung weiterfahren */
    u->x += u->vx * dt;

    /* b) senkrecht: Widerstand, nur die Oberflaeche haelt auf */
    u->vy -= u->vy * DRAG * dt;
    ny = u->y + u->vy * dt;
    for (i = 0; i < SUB_LEN; i++) {
        if (welt_at(&s->w, uboot_zelle(u->x) + i, uboot_zelle(ny)) == '~') an_oberflaeche = 1;
    }
    if (an_oberflaeche) u->vy = 0.0f;
    else u->y = ny;

    /* c) Regeln fuer jede der drei Zellen des U-Boots */
    for (i = 0; i < SUB_LEN; i++) {
        int cx = uboot_zelle(u->x) + i;
        int cy = uboot_zelle(u->y);
        char hier = welt_at(&s->w, cx, cy);
        if (hier == '#' || hier == 'M') {
            s->st = VERLOREN;
        } else if (hier == '*') {
            welt_setzen(&s->w, cx, cy, ' ');   /* in w loeschen, nicht in start */
            s->perlen++;
        } else if (hier == 'F' && s->st == LAEUFT) {
            s->st = GEWONNEN;
        }
    }
}
