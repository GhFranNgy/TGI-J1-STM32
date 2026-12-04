# Nucleo L152RE mit VS Code programmieren (PlatformIO)

## 1. Erweiterungen
| Erweiterung | Wozu | Pflicht? |
|---|---|---|
| **PlatformIO IDE** (platformio.platformio-ide) | Compiler, STM32duino-Core, Hochladen, Serieller Monitor, Debugger | ja |
| **C/C++** von Microsoft (ms-vscode.cpptools) | Autovervollständigung, Fehler-Unterstreichung | wird von PlatformIO automatisch mitinstalliert |
| German Language Pack (MS-CEINTL.vscode-language-pack-de) | VS Code auf Deutsch | optional |

Die Arduino-Erweiterung von Microsoft (vscode-arduino) bitte **nicht** zusätzlich installieren, sie ist eingestellt und beißt sich mit PlatformIO.

## 2. Einrichtung (einmalig)
1. VS Code installieren: https://code.visualstudio.com
2. Links „Erweiterungen“ (Strg+Umschalt+X) → „PlatformIO IDE“ → Installieren. Dauert ein paar Minuten (lädt Python/Toolchain), danach VS Code neu starten. Links erscheint das Ameisen-Symbol.
3. Windows: Falls der Nucleo beim Hochladen nicht gefunden wird, ST-Link-Treiber installieren (ST „STSW-LINK009“) oder in `platformio.ini` auf `upload_protocol = mbed` umstellen (dann ohne Treiber, per USB-Laufwerk).

## 3. Unseren Sketch öffnen
Im Ordner `muehle/matrix/` liegt schon eine fertige `platformio.ini`.
1. Datei → **Ordner öffnen…** → den Ordner `matrix` wählen (der, in dem `platformio.ini` liegt, **nicht** `muehle_matrix`).
2. PlatformIO erkennt das Projekt. Beim ersten Mal lädt es die Plattform „ststm32“ und den Arduino-Core herunter (einige Minuten, Internet nötig).
3. `muehle_matrix/` bleibt ein normaler Arduino-Sketch: dieselben Dateien öffnen sich weiter in der Arduino IDE.

## 4. Bauen, Flashen, Monitor
Unten in der blauen Statusleiste:
| Symbol | Funktion | Tastenkürzel |
|---|---|---|
| ✓ | Kompilieren (Build) | Strg+Alt+B |
| → | Hochladen auf den Nucleo | Strg+Alt+U |
| Stecker | Serieller Monitor (115200 Baud) | Strg+Alt+S |
| Mülleimer | Clean (bei komischen Fehlern) | |

Nucleo per USB (Mini-USB am ST-Link-Teil) anstecken, dann →. Fertig ist es, wenn im Terminal `SUCCESS` steht.

## 5. Neues Projekt selbst anlegen (falls gebraucht)
PlatformIO-Home (Ameise → „Open“) → **New Project** → Name eingeben, Board: **ST Nucleo L152RE**, Framework: **Arduino** → Finish. Der Code kommt nach `src/main.cpp`, dort ganz oben `#include <Arduino.h>` schreiben (in .ino-Dateien macht PlatformIO das selbst).

## 6. Typische Probleme
| Meldung | Lösung |
|---|---|
| `Error: libusb_open() failed` / `no ST-Link detected` | ST-Link-Treiber fehlt → Treiber installieren oder `upload_protocol = mbed` |
| `Please specify upload_port` / Laufwerk nicht gefunden (bei mbed) | Laufwerk NODE_L152RE im Explorer sichtbar? Anderes USB-Kabel (manche können nur laden) |
| Rote Unterstreichungen, Build geht aber | IntelliSense neu laden: Strg+Umschalt+P → „PlatformIO: Rebuild IntelliSense Index“ |
| Erster Build hängt bei „Installing ststm32“ | Schul-Proxy/Firewall blockiert registry.platformio.org → zu Hause oder per Handy-Hotspot einmal laden |
