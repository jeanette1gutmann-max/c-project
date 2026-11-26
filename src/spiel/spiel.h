/* spiel.h -- Modul spiel: Regeln (Minen, Perlen, Hafen, Neustart) */
#ifndef SPIEL_H
#define SPIEL_H

#include "welt.h"
#include "uboot.h"

typedef enum { LAEUFT, VERLOREN, GEWONNEN } status;

typedef struct {
    welt start;          /* die Welt beim Laden, fuer den Neustart */
    welt w;              /* die Welt waehrend der Fahrt, Perlen verschwinden */
    uboot u;
    int perlen;          /* eingesammelt */
    int perlen_gesamt;   /* im Level vorhanden */
    status st;
} spiel;

/* Startet ein Spiel mit einer fertigen Welt (z.B. im Test von Hand gebaut). */
void spiel_init(spiel *s, const welt *start);

/* Laedt ein Level aus einer Datei und startet das Spiel. 0 bei Erfolg, -1 bei Fehler. */
int spiel_laden(spiel *s, const char *pfad);

/* Alles auf den Anfang, die Perlen kommen zurueck. */
void spiel_neustart(spiel *s);

/* Ein Zeitschritt: Physik und Regeln */
void spiel_schritt(spiel *s, float dt);

#endif /* SPIEL_H */
