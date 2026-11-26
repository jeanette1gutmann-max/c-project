/* uboot.h -- Modul uboot: Position, Tempo und Physik des U-Boots
 *
 * Kennt kein Terminal und keine Tasten: Das Uebersetzen von Tasten in
 * uboot_tauchen und uboot_tempo passiert in main.c.
 */
#ifndef UBOOT_H
#define UBOOT_H

#include "welt.h"

#define SUB_LEN 3
#define SUB_SPRITE "=o>"
#define TEMPO_START 8.0f

typedef struct {
    float x;    /* linke Zelle (Heck) */
    float y;
    float vx;   /* Zellen pro Sekunde, nach rechts */
    float vy;   /* Zellen pro Sekunde, positiv heisst nach unten */
} uboot;

/* U-Boot an (x, y) mit Starttempo, ohne senkrechte Bewegung */
void uboot_start(uboot *u, float x, float y);

/* Schub nach oben (richtung -1) oder unten (richtung +1) */
void uboot_tauchen(uboot *u, int richtung);

/* Tempo erhoehen (+1) oder verringern (-1), begrenzt */
void uboot_tempo(uboot *u, int richtung);

/* Ein Zeitschritt: fahren, vor Fels stehen bleiben, Wasserwiderstand */
void uboot_bewegen(uboot *u, const welt *w, float dt);

/* Position in Zellen: abrunden, auch bei negativen Werten richtig */
int uboot_zelle(float v);

#endif /* UBOOT_H */
