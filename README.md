# MosaicIt!

MosaicIt! setzt ein großes Foto aus vielen kleinen Bildern zusammen. Aus der Ferne erkennt man das Motiv, aus der Nähe die einzelnen Fotos. Die Anwendung arbeitet lokal und bietet eine deutsche und eine englische Oberfläche.

| Ausgangsbild | Fotomosaik | Detail oben links |
| --- | --- | --- |
| ![Bucht mit Booten](archive/homepage/imgs/sea.jpg) | ![Die Bucht als Fotomosaik](archive/homepage/imgs/mosaic_croatia_small.jpg) | ![Einzelne Fotos als Kacheln](archive/homepage/imgs/mosaic_topleft.jpg) |

Die drei Bilder stammen von der [Homepage zu Version 1.0](archive/homepage/index.html). Das vollständige Mosaik hatte laut damaliger Beschreibung 80 Megapixel.

## Aktueller Stand

**MosaicIt! startet unter Windows x64 mit MSVC 2022 und Qt 6.12.1.** Der [CMake-Build](CMakeLists.txt) basiert auf dem Programmstand vom 5. Januar 2017 (`1be81f0`). In Debug und Release sind Hauptfenster, Ressourcen, deutsche Übersetzung und die beiden Handbücher geprüft. Tests mit historischen Bilddatenbanken und ein Vergleich der gerenderten Mosaike stehen noch aus.

Die [Build-Anleitung](docs/BUILD.md) zeigt die Einrichtung und die Testbefehle. Nach dem Release-Build startet `build\qt6-x64\bin\Release\MosaicIt.cmd` die Anwendung auf dem Entwicklungsrechner auch per Doppelklick. Für die Weitergabe an andere Rechner gibt es noch kein neues Installationspaket.

## So entsteht ein Mosaik

1. **Fotos erfassen.** Einen Ordner mit JPEG-, PNG- oder BMP-Dateien wählen. Auf Wunsch durchsucht MosaicIt! auch Unterordner. Die Anwendung ermittelt für jedes Bild die mittlere Farbe und speichert die Ergebnisse in einer Bilddatenbank (`.mib`).
2. **Motiv und Raster wählen.** Ein Ausgangsbild laden, Größe und Anzahl der Kacheln einstellen und zwischen Zuschneiden und Skalieren wählen. Mindestabstand und Wiederholungsgrenze bestimmen, wie oft dasselbe Foto zu sehen ist.
3. **Mosaik berechnen.** MosaicIt! sucht zu jedem Rasterfeld ein farblich passendes Foto. Optional lässt sich das Ausgangsbild über die Kacheln blenden. Der Speicherdialog bietet JPEG an.

Die Datenbank enthält Dateipfade und Bildmerkmale. Die Fotos müssen am gespeicherten Ort verfügbar bleiben. **Beim Testen immer neue Zieldateien verwenden.** Der alte Dialog zum Anlegen einer Datenbank kann eine vorhandene Datei nach der Überschreibbestätigung schon vor der Bildanalyse löschen.

## Orientierung im Projekt

| Dokument | Inhalt |
| --- | --- |
| [Windows-Build und erster Test](docs/BUILD.md) | CMake, Qt 6, MSVC 2022, Übersetzungen, Hilfe und historische Build-Wege |
| [Architektur](docs/ARCHITEKTUR.md) | Programmablauf, Datenformat, Kachelauswahl und technische Risiken |
| [Roadmap](docs/ROADMAP.md) | Nächste Schritte und Abgleich mit den 55 historischen Aufgaben |
| [Änderungsverlauf](CHANGELOG.md) | Version 1.0, spätere Entwicklung und Wiederaufnahme |
| [Deutsches Handbuch](doc/end-user/html/ger/overview.html) und [English manual](doc/end-user/html/engl/overview.html) | Bedienung und Screenshots der ursprünglichen Version |

Die Handbücher und die [archivierte Website](archive/homepage/index.html) lassen sich nach dem Klonen direkt im Browser öffnen. Auf der archivierten Website sind die alte Kontaktadresse entfernt und externe Links deaktiviert. Die Angaben zu Systemanforderungen und Downloads stammen aus dem Jahr 2010.

### Lokales Projektarchiv

Im Projektstamm kann zusätzlich der Ordner `MosaicIt-Archiv/` liegen. Seine `README.md` beschreibt die historischen Pakete, Testdaten und Originale. Git ignoriert den gesamten Ordner. Er fehlt daher in einem frischen Klon und muss separat gesichert werden. Beim Weitergeben einer Kopie des Arbeitsordners das Privatarchiv auslassen.

## Lizenz

MosaicIt! wurde von Benjamin Caspari entwickelt. Der Text der GNU General Public License, Version 2, steht in [COPYING](COPYING). Die [Quelltextvorlage](doc/header.txt) nennt Version 2. Der [Info-Dialog](aboutdlg.ui) und das [englische Handbuch](doc/end-user/html/engl/chapter6.html) nennen Version 2 oder eine spätere Version. Diese Angaben sind vor einer neuen Veröffentlichung zu klären.
