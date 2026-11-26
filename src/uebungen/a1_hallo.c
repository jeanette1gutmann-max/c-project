/* a1_hallo.c -- Aufgabe 1: Hallo, Terminal
 *
 * Schaltet das Terminal um, zeigt einen gruenen Text, wartet auf q
 * und stellt das Terminal wieder her.
 */
#include <stdio.h>
#include "tui.h"

int main(void)
{
    /* Terminal vorbereiten. Schlaegt fehl, wenn die Ausgabe kein Terminal
     * ist, z.B. bei ./build/a1_hallo > aus.txt */
    if (tui_init() != 0) {
        fprintf(stderr, "Fehler: Die Ausgabe ist kein Terminal.\n");
        return 1;
    }

    tui_clear();                                      /* Bildpuffer leeren   */
    tui_text(2, 1, "Hallo, Terminal!", TUI_COLOR_GREEN);
    tui_text(2, 3, "Druecke q zum Beenden.", TUI_COLOR_DEFAULT);
    tui_present();                                    /* erst jetzt sichtbar */

    /* Warten, bis q gedrueckt wird. tui_sleep_ms schont den Prozessor. */
    while (tui_poll_key() != 'q') {
        tui_sleep_ms(10);
    }

    tui_shutdown();                                   /* Terminal zuruecksetzen */
    printf("Programm sauber beendet.\n");
    return 0;
}
