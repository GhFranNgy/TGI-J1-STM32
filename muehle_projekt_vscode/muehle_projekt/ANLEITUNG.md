# Waveshare 64x64 Matrix am Nucleo L152RE zum Laufen bringen

Sketch-Ordner: `muehle_matrix/` (muehle_matrix.ino, hub75.h, hub75.cpp).
Keine extra Bibliothek nötig: Die bekannten Matrix-Bibliotheken (Adafruit Protomatter, SmartMatrix, ESP32-HUB75-DMA …) laufen nicht auf dem STM32L1. Deshalb steckt ein eigener kleiner Treiber in `hub75.cpp`.

## 1. Arduino IDE einrichten (einmalig)
1. Datei → Einstellungen → „Zusätzliche Boardverwalter-URLs“:
   `https://github.com/stm32duino/BoardManagerFiles/raw/main/package_stmicroelectronics_index.json`
2. Werkzeuge → Board → Boardverwalter → „STM32 MCU based boards“ installieren.
3. Werkzeuge → Board: **Nucleo-64**, Board part number: **Nucleo L152RE**, Upload method: **Mass Storage** (oder SWD).
4. Ordner `muehle_matrix` öffnen, hochladen.

(Wenn ihr in der Schule schon Arduino mit dem Nucleo nutzt, sind Schritt 1 bis 3 vermutlich schon erledigt.)

## 2. Strom (wichtig!)
- Die Matrix bekommt **eigene 5 V** über das rot/schwarze Stromkabel. Netzteil **5 V, mindestens 4 A**. Ganz weiß bei voller Helligkeit zieht die Matrix mehrere Ampere.
- **Niemals** die Matrix aus dem 5V-Pin des Nucleo versorgen.
- Der Nucleo läuft über USB. Die Masse ist über die GND-Leitungen im HUB75-Kabel gemeinsam, das muss so sein.
- Erst Kabel stecken, dann Strom an.

## 3. Verkabelung
**Siehe Bild `verkabelung.png`.** Die Kabel laufen als zwei gerade Streifen vom IN-Stecker der Matrix zu den beschrifteten Buchsenleisten rechts am Lernboard (Kabel Stecker → Buchse).

| Matrix linke Stiftreihe | Board | | Matrix rechte Stiftreihe | Board |
|---|---|---|---|---|
| R1 | C 0 | | G1 | B 0 |
| B1 | C 1 | | GND | GND |
| R2 | C 2 | | G2 | B 1 |
| B2 | C 3 | | E | B 2 |
| A | C 4 | | B | B 3 |
| C | C 5 | | D | B 4 |
| CLK | C 6 | | LAT | B 5 |
| OE | C 7 | | GND | GND |

Vorher den RGB-LED-Schalter am Board auf OFF stellen. Mit Flachbandkabel: siehe `verkabelung_flachband.png`.

## 4. Was das Testprogramm zeigt
1. Ganz rot, grün, blau, weiß (je 1 s)
2. Weißer Rahmen, rotes Quadrat oben links, grünes oben rechts, blaues unten links
3. Vier Farbverläufe (rot, grün, blau, weiß) von dunkel nach hell
4. Das Mühle-Brett aus dem Excel-Entwurf mit Steinen und Cursor

## 5. Fehlersuche
| Symptom | Ursache / Lösung |
|---|---|
| Gar nichts leuchtet | Netzteil an? OE/LAT/CLK richtig? Am OUT- statt IN-Stecker? |
| Nur obere oder untere Hälfte falsch | R1/G1/B1 bzw. R2/G2/B2 vertauscht oder lose |
| Bild doppelt / Streifen, nur 16 Zeilen sauber | E-Leitung (B 2) fehlt oder lose |
| Zeilen in falscher Reihenfolge | A–E vertauscht |
| Farben vertauscht | R/G/B-Kabel tauschen |
| Bild steht auf dem Kopf | Panel drehen (oder im Code x→63−x, y→63−y) |
| Flackert / zufällige Pixel | Kabel kürzer machen; GND doppelt verbinden; notfalls Pegelwandler 74HCT245 (3,3 V → 5 V) |
| Netzteil bricht bei Weiß ein | stärkeres Netzteil, oder Weiß-Test weglassen |

Einstellungen in `hub75.cpp`: `BASE_US` (Helligkeit/Bildrate, 8–16), `HUB75_FM6126A_INIT` (Init für Panels mit FM6126A-Chip, schadet sonst nicht). Farbtiefe `HUB75_BITS` in `hub75.h` (4 = 16 Stufen pro Farbe).

## 6. Treiber benutzen
```cpp
hub75_init();                          // einmal in setup()
hub75_clear();                         // alles schwarz
hub75_pixel(x, y, r, g, b);            // 0..63, Farben 0..255
hub75_rect(x0, y0, x1, y1, r, g, b);   // gefülltes Rechteck inkl. Ränder
hub75_fill(r, g, b);
```
Das Bild wird im Hintergrund per Timer-Interrupt (TIM6) ständig aufgefrischt. `loop()` kann also ganz normal Spiellogik machen, `delay()` stört nicht.
