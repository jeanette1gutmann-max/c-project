/* welt.c -- Modul welt */
#include "welt.h"

#include <stdio.h>
#include <string.h>

/* Hilfsfunktion nur fuer dieses Modul: static, steht nicht im Header */
static void welt_leeren(welt *w)
{
    int x, y;
    for (y = 0; y < H_MAX; y++) {
        for (x = 0; x < W_MAX; x++) {
            w->zellen[y][x] = ' ';
        }
    }
    w->breite = 0;
    w->hoehe = 0;
}

int welt_laden(welt *w, const char *pfad)
{
    char zeile[W_MAX + 4];
    FILE *f;
    int x;

    f = fopen(pfad, "r");
    if (f == NULL) return -1;

    welt_leeren(w);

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

char welt_at(const welt *w, int x, int y)
{
    if (y < 0) return '~';
    if (x < 0 || x >= w->breite || y >= w->hoehe) return '#';
    return w->zellen[y][x];
}

void welt_setzen(welt *w, int x, int y, char ch)
{
    if (x < 0 || y < 0 || x >= w->breite || y >= w->hoehe) return;
    w->zellen[y][x] = ch;
}
