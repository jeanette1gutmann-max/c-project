# Anleitung: Dein U-Boot-Spiel – von null erklärt

Diese Anleitung setzt **kein Vorwissen** voraus. Lies sie von oben nach unten und
mach jeden Schritt am Rechner mit. Wenn etwas nicht klappt: Abschnitt 10 („Wenn's hakt").

---

## 0. Das große Bild – was ist was?

Stell dir vor, du willst einen Kuchen backen:

| Begriff | Im Kuchen-Bild | Was es wirklich ist |
|---|---|---|
| **C-Code** (`.c`, `.h`) | das Rezept | Text, den Menschen schreiben |
| **Compiler** (`gcc`) | der Bäcker | übersetzt das Rezept in etwas, das der Computer ausführen kann |
| **Programm** (`a1_hallo`) | der fertige Kuchen | die Datei, die man startet |
| **CMake** | der Küchenplan | sagt dem Bäcker, welche Rezepte er in welcher Reihenfolge backen soll |
| **Docker / Devcontainer** | eine fertig eingerichtete Küche in einer Kiste | ein kleiner Linux-Computer *in* deinem Windows, mit allen Werkzeugen schon drin |
| **VS Code** | deine Arbeitsfläche | der Editor, in dem du alles schreibst, startest und siehst |
| **Terminal** | du redest direkt mit dem Bäcker | ein Fenster, in das du Befehle tippst |
| **Git** | Fotos von jedem Zwischenstand | speichert jede Version deines Codes, du kannst jederzeit zurück |
| **GitHub** | ein Fotoalbum in der Cloud | eine Webseite, auf der deine Git-Versionen online liegen |

**Warum Docker?** Das Spiel braucht Linux-Funktionen, die es unter Windows nicht gibt.
Statt Linux zu installieren, startet Docker einen Mini-Linux-Rechner („Container"). Jeder
in deinem Kurs hat damit **genau dieselbe** Umgebung – egal ob Windows, Mac oder Linux.

---

## 1. Was ich in deinem Projekt gemacht habe

Dein Projekt war schon angefangen. Ich habe:

1. **Fehler behoben**
   - `src/tui/tui.c`: Die Zeile `clock_gettime(...)` war auskommentiert (`//`). Ohne sie
     liefert die Zeitmessung Zufallswerte, und das Spiel läuft nicht gleichmäßig.
   - `src/main.c`: Da stand `prinf` statt `printf` und eine Variable `tiefe`, die es nicht
     gab. Das ist jetzt ein sauberer `#ifdef DEBUG`-Block.
   - `src/uebungen/a3_welt.c`: Code stand *nach* dem Ende von `main` – das versteht der
     Compiler nicht. Komplett neu geschrieben.
2. **Alle Aufgaben aus der Vorlesung gelöst**: 1, 2, 3, 4, 5a, 5b (Hausaufgabe) und 6.
3. **Level-Dateien angelegt**: `levels/aufgabe.txt` und `levels/level1.txt`.
4. **Getestet**: Alles baut ohne eine einzige Warnung, das Testprogramm meldet 13 × „ok".
5. **4 Git-Commits** angelegt, einen pro Aufgabenblock (noch *nicht* zu GitHub hochgeladen).

So sieht dein Projekt jetzt aus:

```
c-project/
├── CMakeLists.txt        ← Küchenplan: welche Programme gebaut werden
├── ANLEITUNG.md          ← diese Datei
├── levels/
│   ├── aufgabe.txt       ← kleines Level (80 Zeichen breit)
│   └── level1.txt        ← großes Level (220 Zeichen breit)
└── src/
    ├── main.c            ← Hausaufgabe: gibt Argumente aus
    ├── konfig.h          ← Beispiel für #define und Include-Guard
    ├── tui/              ← Bibliothek vom Professor (Bildschirm, Tasten, Zeit)
    ├── uebungen/         ← Aufgaben 1–5, jede ist ein eigenes Programm
    │   ├── a1_hallo.c   a2_uboot.c   a3_welt.c
    │   ├── a4_level.c   a5a_fahrt.c  a5b_spiel.c
    └── spiel/            ← Aufgabe 6: das Spiel, aufgeteilt in Module
        ├── welt.h/.c     uboot.h/.c    spiel.h/.c
        ├── main.c        ← Tasten + Zeichnen
        └── test_spiel.c  ← Tests ohne Bildschirm
```

---

## 2. Das Terminal – die wichtigsten 8 Befehle

Das Terminal ist ein Textfenster. Du tippst einen Befehl und drückst **Enter**.
Im Container (Linux) gelten diese Befehle:

| Befehl | Bedeutung | Beispiel |
|---|---|---|
| `pwd` | **Wo bin ich?** (print working directory) | `pwd` → `/workspaces/c-project` |
| `ls` | **Was liegt hier?** (list) | `ls src` |
| `cd ORDNER` | **Gehe in Ordner** (change directory) | `cd src` |
| `cd ..` | eine Ebene **zurück nach oben** | |
| `cat DATEI` | Datei **anzeigen** | `cat levels/aufgabe.txt` |
| `mkdir NAME` | Ordner **anlegen** | `mkdir levels` |
| `echo $?` | Rückgabewert des letzten Programms (0 = alles gut) | |
| `clear` | Bildschirm leeren | |

**Tipps, die dir viel Tipparbeit sparen:**
- **Tab-Taste**: Fang einen Namen an (`./build/a1`) und drück Tab – das Terminal ergänzt den Rest.
- **Pfeil hoch ↑**: holt den letzten Befehl zurück.
- **Strg+C**: bricht ein laufendes Programm ab.
- `./` heißt „hier in diesem Ordner". `./build/a1_hallo` = „starte die Datei `a1_hallo` im Ordner `build`".

> **Achtung, zwei Terminals:** Unter Windows gibt es PowerShell (dort heißt `ls` z.B.
> auch `ls`, aber vieles ist anders). Das Spiel läuft **nur im Linux-Terminal im Container**.
> Wie du dahin kommst, steht in Abschnitt 4.

---

## 3. VS Code – deine Arbeitsfläche

Wenn du VS Code öffnest, siehst du:

```
┌──┬────────────┬─────────────────────────────────┐
│📄│ EXPLORER   │  a1_hallo.c                     │
│🔍│ ▸ levels   │  #include <stdio.h>             │
│⑂ │ ▸ src      │  ...                            │
│▷ │  CMakeL... │                                 │
│🧱│            ├─────────────────────────────────┤
│  │            │ TERMINAL                        │
│  │            │ root@...:/workspaces/c-project# │
└──┴────────────┴─────────────────────────────────┘
 [>< Dev Container: c-project-devcontainer]   ← unten links
```

- **Ganz links (Aktivitätsleiste):** 📄 Explorer (Dateien), 🔍 Suche, ⑂ Git, ▷ Debuggen,
  🧱 CMake (das Symbol mit dem Dreieck).
- **Mitte:** der Editor, in dem du Code liest und schreibst.
- **Unten:** das Terminal. Öffnen mit **Strg+ö** (deutsche Tastatur) oder Menü *Terminal → Neues Terminal*.
- **Befehlspalette:** **Strg+Shift+P** – hier kannst du jeden VS-Code-Befehl suchen.

Wichtige Tasten: **Strg+S** speichern · **Strg+P** Datei suchen · **F5** Debuggen starten ·
**Strg+Klick** auf einen Funktionsnamen springt zu ihrer Definition.

---

## 4. Das Projekt im Container öffnen (jedes Mal so starten)

1. **Docker Desktop starten** (Windows-Startmenü → „Docker Desktop"). Warte, bis unten
   links im Docker-Fenster „Engine running" steht.
2. **VS Code öffnen** → *Datei → Ordner öffnen* → `C:\Users\Ralph\c-project`.
3. VS Code fragt meistens unten rechts *„Reopen in Container"* → **klicken**.
   Fragt es nicht: **Strg+Shift+P** → tippe `Reopen in Container` → Enter.
4. Warte, bis **unten links** in Blau steht: **`Dev Container: c-project-devcontainer`**.
   Jetzt arbeitest du im Linux-Container.
5. Terminal öffnen (**Strg+ö**). Die Zeile sollte so aussehen:
   `root@...:/workspaces/c-project#` – das ist das Linux-Terminal. 

---

## 5. Bauen (kompilieren)

**Weg A – mit der Maus (CMake-Seitenleiste):**
1. Links auf das CMake-Symbol 🧱 klicken.
2. Bei *Build* auf das kleine Bauen-Symbol klicken (oder unten in der blauen Leiste auf **Build**).
3. Fragt VS Code nach einem „Kit": **GCC** auswählen.
4. Im Ausgabefenster muss am Ende stehen: `Build finished with exit code 0`.

**Weg B – im Terminal (das verstehst du dann richtig):**
```bash
cmake -S . -B build        # 1. Konfigurieren: CMake liest CMakeLists.txt, erzeugt den Bauplan in build/
cmake --build build        # 2. Bauen: alle Programme übersetzen
```
Nur ein Programm bauen: `cmake --build build --target a1_hallo`

Danach liegen die fertigen Programme im Ordner `build/`. Der Ordner wird **nicht** in Git
gespeichert (steht in `.gitignore`), weil man ihn jederzeit neu bauen kann.

---

## 6. Spielen – alle Programme

**Immer aus dem Projektordner starten** (nicht aus `build/`), sonst findet das Programm
die Level-Dateien nicht. Mach das Terminal-Fenster ruhig groß.

| Befehl | Aufgabe | Was passiert | Tasten |
|---|---|---|---|
| `./build/MyCProject-ex a b c` | Hausaufgabe | gibt die Argumente aus | – |
| `./build/a1_hallo` | 1 | grüner Text „Hallo, Terminal!" | `q` Ende |
| `./build/a2_uboot` | 2 | U-Boot `=o>` frei bewegen | Pfeile, `q` |
| `./build/a3_welt` | 3 | U-Boot in einer Welt aus Fels | Pfeile, `q` |
| `./build/a4_level` | 4 | Level aus Datei, Kamera folgt | Pfeile, `q` |
| `./build/a4_level levels/level1.txt` | 4 | großes Level | Pfeile, `q` |
| `./build/a5a_fahrt` | 5a | U-Boot fährt selbst und gleitet | Pfeile/WASD, `q` |
| `./build/a5b_spiel` | 5b | **das echte Spiel**: Perlen `*`, Minen `M`, Hafen `F` | Pfeile/WASD, `r` Neustart, `q` |
| `./build/a6_uboot` | 6 | dasselbe Spiel, sauber in Module aufgeteilt | wie 5b |
| `./build/a6_test` | 6 | prüft die Spiellogik ohne Bildschirm | – |

**Spielregeln (5b/6):** Das U-Boot fährt von selbst nach rechts. ↑/↓ tauchen,
←/→ langsamer/schneller. Fels `#` oder Mine `M` = verloren. Perlen `*` einsammeln.
Hafen `F` erreichen = gewonnen.

**Proben aus der Vorlesung („Fertig, wenn"):**
```bash
./build/a1_hallo > aus.txt ; echo $?     # Fehlermeldung, dann 1
./build/a4_level gibtesnicht.txt ; echo $?   # "Konnte Level ... nicht laden", dann 1
./build/a6_test                          # 13x ok, "0 Fehler"
```

---

## 7. Was du in jeder Aufgabe lernst (zum Nachlesen im Code)

Öffne die Datei und lies die Kommentare (`/* ... */`) – ich habe sie bewusst ausführlich gehalten.

- **Aufgabe 1 – `a1_hallo.c`:** Wie ein Programm eine **Bibliothek** benutzt (`#include "tui.h"`)
  und wie CMake sie dazulinkt (`target_link_libraries`). `return 1` = Fehler, `return 0` = Erfolg.
- **Aufgabe 2 – `a2_uboot.c`:** Die **Spielschleife** (Eingabe → Regeln → Zeichnen → Warten),
  `switch` für Tasten, `char status[80]` als **Array** für Text, `#define` für Konstanten.
- **Aufgabe 3 – `a3_welt.c`:** **2D-Array** `welt[y][x]` (erst Zeile, dann Spalte!).
  `welt_at()` prüft die Grenzen, weil **C das nicht selbst tut**.
- **Aufgabe 4 – `a4_level.c`:** **Dateien lesen** (`fopen`, `fgets`, `fclose`) und **Pointer**:
  `welt_laden(pfad, &breite, &hoehe)` – das `&` gibt die *Adresse* weiter, damit die Funktion
  die Variablen des Aufrufers ändern kann. `argv[1]` = erstes Argument auf der Kommandozeile.
- **Aufgabe 5a – `a5a_fahrt.c`:** **Structs** bündeln zusammengehörige Daten
  (`welt`, `uboot`). `u->x` heißt „Feld x des Structs, auf das u zeigt". Physik mit `float`.
- **Aufgabe 5b – `a5b_spiel.c`:** `enum` für den Status, **Struct-Kopie** `s->w = s->start`
  für den Neustart (bringt alle Perlen zurück).
- **Aufgabe 6 – `src/spiel/`:** **Module**: jede `.h`-Datei ist die *Speisekarte*
  (was es gibt), die `.c`-Datei die *Küche* (wie es gemacht wird). Die Logik kennt das
  Terminal nicht – deshalb kann `a6_test` sie ohne Bildschirm testen.

---

## 8. Debuggen – dem Programm beim Laufen zuschauen

1. Links auf CMake 🧱 → unter *Debug* bzw. *Launch* das Ziel auswählen, z.B. `a6_test`.
2. In einer `.c`-Datei **links neben die Zeilennummer klicken** → ein roter Punkt erscheint
   (= **Haltepunkt**). Probier es in `src/spiel/test_spiel.c` bei `fehler += pruefe(...)`.
3. **F5** drücken. Das Programm hält am roten Punkt an.
4. Links siehst du alle **Variablen** und ihre Werte. Mit **F10** gehst du eine Zeile weiter,
   mit **F11** springst du *in* eine Funktion hinein, **F5** läuft bis zum nächsten Haltepunkt.

> Spiele mit Bildschirm (a1–a6_uboot) besser im Terminal starten. Im Debugger
> funktionieren die Tasten oft nicht richtig. Zum Debuggen eignen sich `a6_test` und
> `MyCProject-ex` am besten.

---

## 9. Git und GitHub – Speicherstände

### Das Prinzip in 4 Wörtern: **ändern → add → commit → push**

```
 deine Dateien  --git add-->  "Bereitstellung"  --git commit-->  lokales Repository  --git push-->  GitHub
  (Arbeitsplatz)               (Einkaufswagen)                    (Fotoalbum auf PC)                 (Cloud)
```

| Befehl | Was er tut |
|---|---|
| `git status` | Was hat sich geändert? (rot = nicht bereitgestellt, grün = bereitgestellt) |
| `git add DATEI` | Datei in den „Einkaufswagen" legen. `git add .` = alles |
| `git commit -m "Text"` | Speicherstand anlegen, mit einer kurzen Beschreibung |
| `git log --oneline` | Liste aller Speicherstände |
| `git diff` | Zeigt genau, welche Zeilen sich geändert haben |
| `git push` | Speicherstände zu GitHub hochladen |
| `git pull` | Neueste Version von GitHub holen |

### Was schon passiert ist
Ich habe 4 Commits angelegt. Schau sie dir an:
```bash
git log --oneline
```
Du siehst:
```
0591abb Aufgabe 6: Module welt, uboot, spiel und Testprogramm
4ab8869 Aufgabe 5a/5b: Structs, Physik, Minen, Perlen und Hafen
6486b6f Aufgabe 4: Level aus Datei laden, Kamera
47790d4 Aufgaben 1-3: Bibliothek tui, Hallo Terminal, U-Boot, Unterwasserwelt
351fc77 debug config
```

### Deine erste eigene Übung (mach das jetzt!)
Diese Anleitung (`ANLEITUNG.md`) ist **noch nicht** committet – das machst du selbst:
```bash
git status                       # ANLEITUNG.md steht rot unter "Untracked files"
git add ANLEITUNG.md
git status                       # jetzt grün
git commit -m "Anleitung hinzugefuegt"
git log --oneline                # dein Commit steht ganz oben
git push                         # alles zu GitHub hochladen
```
Beim ersten `git push` öffnet sich evtl. ein Browserfenster zum **Anmelden bei GitHub** – einfach
anmelden. Danach öffne **github.com/jeanette1gutmann-max/c-project** im Browser: Dort siehst
du jetzt alle Dateien und unter „Commits" deine Speicherstände.

**Dasselbe mit der Maus:** Links auf ⑂ (Git) → bei der Datei auf **+** klicken (= add) →
oben eine Nachricht eintippen → **✓ Commit** → **Sync Changes / Push**.

### Zurück zu einem alten Stand (nur anschauen)
```bash
git checkout 6486b6f     # Projekt sieht aus wie nach Aufgabe 4
git checkout main        # wieder zurück zum neuesten Stand
```

---

## 10. Wenn's hakt

| Meldung / Problem | Ursache | Lösung |
|---|---|---|
| `Fehler: Die Ausgabe ist kein Terminal.` | Programm im Ausgabefenster statt im Terminal gestartet | Im Terminal mit `./build/...` starten |
| `Konnte Level 'levels/aufgabe.txt' nicht laden.` | Du bist im falschen Ordner | `cd /workspaces/c-project`, dann neu starten |
| `No such file or directory` bei `./build/...` | Noch nicht gebaut | `cmake --build build` |
| `undefined reference to 'floorf'` | Mathebibliothek fehlt | In CMake `m` bei `target_link_libraries` ergänzen |
| `tui.h: No such file or directory` | Include-Pfad fehlt | `target_include_directories(tui PUBLIC ...)` prüfen |
| Unten links steht **nicht** „Dev Container" | Du bist unter Windows, nicht im Container | Abschnitt 4, Schritt 3 |
| „Docker is not running" | Docker Desktop ist aus | Docker Desktop starten, warten |
| Terminal sieht nach Absturz kaputt aus | Roh-Modus hängt | `reset` tippen und Enter (auch wenn du nichts siehst) |
| Spiel ruckelt / sieht abgeschnitten aus | Terminal zu klein | Terminal-Fenster größer ziehen |

**Fehlermeldungen lesen:** Der Compiler sagt immer `datei.c:ZEILE:SPALTE: error: ...`.
Strg+Klick auf diesen Text springt direkt zur Stelle. Fang immer mit der **ersten**
Fehlermeldung an – die späteren sind oft nur Folgefehler.

---

## 11. Spickzettel

```bash
# Bauen
cmake -S . -B build && cmake --build build
# Spielen
./build/a5b_spiel
./build/a6_uboot levels/level1.txt
# Testen
./build/a6_test
# Git
git status
git add .
git commit -m "Was ich gemacht habe"
git push
```

**Ideen zum Weitermachen** (stehen in der Vorlesung unter „Übungen zur Vertiefung"):
eigenes Level in `levels/` bauen (jede Textdatei mit `~ # M * F` geht!), Sauerstoffanzeige,
Bestenliste in einer Datei, Rumpf mit 3 Leben.

---

## 12. Docker Desktop – Einführung mit Übung

### Wofür ist Docker?
Das klassische Problem: „Bei mir läuft's, beim Professor nicht" – weil er einen anderen Compiler
oder eine andere Version hat. **Docker** packt eine komplette kleine Linux-Umgebung mit allen
Werkzeugen in eine Box, die auf jedem Rechner gleich läuft. Für uns heißt das: Der Linux-Compiler
`gcc` läuft auf deinem Windows-Rechner, ohne dass du Linux installieren musst.

### Die 3 wichtigsten Begriffe

| Begriff | Vergleich | Was es ist |
|---|---|---|
| **Image** | Backrezept / Bauplan | Die Vorlage, die heruntergeladen wird. Sie ändert sich nicht. |
| **Container** | Der fertige Kuchen | Eine laufende Kopie eines Images. Aus einem Image kann man beliebig viele Container machen. |
| **Volume / Mount** | Ein Fenster nach draußen | Ein Ordner von deinem Windows-Rechner, der im Container sichtbar ist. |

**Merksatz:** Alles, was du *im* Container änderst, ist weg, sobald du den Container löschst.
Nur was in einem eingebundenen Ordner liegt, bleibt. Deshalb liegt dein Code im Ordner
`c-project` auf Windows und wird in den Container nur *hineingereicht*.

### Docker Desktop – das Programm mit Fenster
Docker Desktop ist die Oberfläche; im Hintergrund läuft die eigentliche Docker-Maschine.
**Docker Desktop muss gestartet sein**, sonst geht kein `docker`-Befehl (Wal-Symbol 🐳 unten rechts
in der Taskleiste).

Links im Fenster:
- **Containers** – alle Container, laufende und gestoppte. Knöpfe ▶ Start, ■ Stop, 🗑 Löschen.
- **Images** – alle heruntergeladenen Baupläne.
- **Volumes** – gespeicherte Daten (brauchst du erstmal nicht).

Klickst du auf einen Container: Reiter **Logs** (was das Programm ausgibt) und **Exec**
(Befehle *im* Container tippen).

### 🏋️ Übung: „Mein erster Container"
Öffne **PowerShell** (Windows-Taste → „PowerShell" → Enter) und arbeite die Schritte nacheinander ab.

**Schritt 1 – Läuft Docker?**
```powershell
docker version
```
✅ Zwei Blöcke **Client** und **Server** erscheinen.
❌ Fehler beim Server → Docker Desktop starten und warten, bis der Wal ruhig ist.

**Schritt 2 – Hallo Welt** (lädt ein winziges Test-Image, ca. 10 KB, offizielles Docker-Beispiel)
```powershell
docker run hello-world
```
✅ Du siehst `Hello from Docker!`.
👉 In Docker Desktop: Unter **Images** gibt es jetzt `hello-world`, unter **Containers** einen
gestoppten Container mit lustigem Zufallsnamen.

*Frage:* Warum ist der Container sofort gestoppt?
<details><summary>Lösung</summary>Ein Container läuft nur so lange wie sein Programm. Das Programm hat seinen Text ausgegeben und war fertig, also hat sich der Container beendet.</details>

**Schritt 3 – In einen Container „hineinsteigen"** (das Image ist schon da, kein Download)
```powershell
docker run -it --name meinlinux mcr.microsoft.com/devcontainers/cpp:1-debian-12 bash
```
- `-it` → interaktiv, du kannst tippen
- `--name meinlinux` → fester Name statt Zufallsname
- `bash` → das Programm, das im Container läuft: eine Linux-Konsole

Jetzt bist du in Linux! Probier:
```bash
whoami
ls /
gcc --version
echo "Ich war hier" > /tmp/notiz.txt
cat /tmp/notiz.txt
```
Ohne das Fenster zu schließen: In Docker Desktop hat `meinlinux` einen grünen Punkt (läuft).
Mit `exit` verlässt du den Container.

**Schritt 4 – Stoppen, starten, löschen**
```powershell
docker ps -a
```
`meinlinux` steht jetzt auf „Exited". Wieder starten und hinein:
```powershell
docker start -ai meinlinux
```
```bash
cat /tmp/notiz.txt
```
✅ Die Notiz ist **noch da** – derselbe Container. Danach `exit`.

Container löschen (oder in Docker Desktop mit 🗑):
```powershell
docker rm meinlinux
```
*Frage:* Wenn du Schritt 3 wiederholst, ist die Notiz dann noch da?
<details><summary>Lösung</summary>Nein. Es ist ein brandneuer Container aus demselben Bauplan (Image). Die Notiz lag nur im alten Container und ist mit ihm gelöscht worden.</details>

**Schritt 5 – Dein U-Boot-Spiel im Container (Hauptaufgabe)**
```powershell
cd C:\Users\Ralph\c-project
```
```powershell
docker run -it --rm -v "${PWD}:/projekt" -w /projekt mcr.microsoft.com/devcontainers/cpp:1-debian-12 bash
```
- `-v "${PWD}:/projekt"` → dein aktueller Windows-Ordner ist im Container unter `/projekt` sichtbar
- `-w /projekt` → dort startest du
- `--rm` → Container wird beim Verlassen automatisch gelöscht

Im Container:
```bash
ls
cmake -S . -B build-docker
cmake --build build-docker
./build-docker/a5b_spiel
```
✅ Das Spiel läuft! **q** beendet es, dann `exit`.
👉 Beweis, dass der Ordner geteilt ist: Im Windows-Explorer liegt in `C:\Users\Ralph\c-project`
jetzt ein neuer Ordner `build-docker`. Den kannst du danach einfach löschen.

**Bonus-Fragen**
1. Was ist der Unterschied zwischen Image und Container?
2. Warum ist dein Code nach `--rm` nicht weg?
3. Was macht VS Code eigentlich bei „Reopen in Container"?

<details><summary>Lösungen</summary>

1. Das Image ist der Bauplan, der sich nicht ändert. Ein Container ist eine laufende Kopie davon.
2. Dein Code liegt auf Windows. Der Container hat nur durch das „Fenster" (`-v`) darauf geschaut.
3. Genau das, was du in Schritt 5 von Hand gemacht hast: Container starten und Projektordner einbinden. Zusätzlich verbindet es Editor und Terminal mit dem Container. Die Einstellungen stehen in `.devcontainer/devcontainer.json`.
</details>

### Docker-Spickzettel

| Befehl | Was er tut |
|---|---|
| `docker ps` | laufende Container zeigen |
| `docker ps -a` | alle Container, auch gestoppte |
| `docker images` | heruntergeladene Images zeigen |
| `docker run -it IMAGE bash` | neuen Container starten und hineingehen |
| `docker start -ai NAME` | gestoppten Container wieder starten |
| `docker stop NAME` | Container anhalten |
| `docker rm NAME` | Container löschen |
| `exit` | Container-Konsole verlassen |
