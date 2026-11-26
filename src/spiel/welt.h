/* welt.h -- Modul welt: die Unterwasserwelt als 2D-Array */
#ifndef WELT_H
#define WELT_H

#define W_MAX 400
#define H_MAX 40

typedef struct {
    char zellen[H_MAX][W_MAX];
    int breite;
    int hoehe;
} welt;

/* Liest die Level-Datei pfad in w. Rueckgabe: 0 bei Erfolg, -1 bei Fehler. */
int welt_laden(welt *w, const char *pfad);

/* Zeichen an (x, y). Oberhalb der Welt '~', sonst ausserhalb '#'. */
char welt_at(const welt *w, int x, int y);

/* Setzt das Zeichen an (x, y). Positionen ausserhalb werden ignoriert. */
void welt_setzen(welt *w, int x, int y, char ch);

#endif /* WELT_H */
