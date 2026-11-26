/* uboot.c -- Modul uboot */
#include "uboot.h"

#include <math.h>

#define SCHUB 4.0f
#define DRAG 2.0f
#define TEMPO_MIN 2.0f
#define TEMPO_MAX 16.0f

/* Frei ist alles ausser Fels und Oberflaeche. Nur hier gebraucht: static. */
static int frei(const welt *w, int x, int y)
{
    int i;
    for (i = 0; i < SUB_LEN; i++) {
        char c = welt_at(w, x + i, y);
        if (c == '#' || c == '~') return 0;
    }
    return 1;
}

int uboot_zelle(float v)
{
    return (int)floorf(v);
}

void uboot_start(uboot *u, float x, float y)
{
    u->x = x;
    u->y = y;
    u->vx = TEMPO_START;
    u->vy = 0.0f;
}

void uboot_tauchen(uboot *u, int richtung)
{
    u->vy += (float)richtung * SCHUB;
}

void uboot_tempo(uboot *u, int richtung)
{
    u->vx += (float)richtung * 2.0f;
    if (u->vx < TEMPO_MIN) u->vx = TEMPO_MIN;
    if (u->vx > TEMPO_MAX) u->vx = TEMPO_MAX;
}

void uboot_bewegen(uboot *u, const welt *w, float dt)
{
    float nx, ny;

    nx = u->x + u->vx * dt;                 /* waagerecht: vor dem Fels stehen bleiben */
    if (frei(w, uboot_zelle(nx), uboot_zelle(u->y))) u->x = nx;

    u->vy -= u->vy * DRAG * dt;             /* Wasserwiderstand */
    ny = u->y + u->vy * dt;                 /* senkrecht */
    if (frei(w, uboot_zelle(u->x), uboot_zelle(ny))) u->y = ny;
    else u->vy = 0.0f;
}
