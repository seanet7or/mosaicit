# Roadmap für MosaicIt!

Das nächste Ziel ist ein nachvollziehbarer Windows-Build, der eine vorhandene Bilddatenbank lesen und ein vergleichbares Fotomosaik erzeugen kann. Erst mit dieser Referenz lässt sich beurteilen, ob eine Modernisierung Bildqualität, Bedienung und Laufzeit verbessert.

Die Schritte 1 und 2 betreffen die Bereinigung des Altbestands und die Dokumentation. Für die folgenden Schritte sind hier Prüfkriterien und mögliche Vorhaben gesammelt. Termine und Versionsnummern für künftige Veröffentlichungen sind offen.

## Schritt 3 – Bestehende Anwendung bauen und prüfen

**Schritt 3.1 ist abgeschlossen.** Der [Umgebungstest](../tests/qt-smoke/CMakeLists.txt) läuft mit MSVC 2022 und Qt 6.12.1 für Windows x64 in Debug und Release. Die [Build-Anleitung](BUILD.md) dokumentiert die geprüften Werkzeuge und Befehle.

In Schritt 3.2 folgt der erste Build der Anwendung mit CMake und Qt 6. Für den Vergleich mit späteren Versionen sind vier Ergebnisse wichtig.

1. **Build wiederholen können.** Qt-Version, Compiler, Architektur, Befehle und benötigte Plugins dokumentieren. Das [Visual-Studio-Projekt](../MosaicIt.vcxproj) enthält feste Pfade für Qt 5.7 und MSVC 2015 x64. Im [qmake-Projekt](../MosaicIt.pro) stehen noch Verweise auf entfernte Debug-Dateien. Die für den gewählten Build nötigen Korrekturen getrennt von Funktionsänderungen halten. Aus einem frischen Arbeitsverzeichnis bauen und die Anwendung auch aus einem anderen Verzeichnis mit Leerzeichen starten.
2. **Datenbank lesen und schreiben.** Eine Kopie einer historischen `.mib` im Format MIDB 1.0 mit [PictureDatabase](../picturedatabase.cpp) und [PictureInfo](../pictureinfo.cpp) einlesen. Anzahl, Dateinamen, Farben und Maße stichprobenartig prüfen. Alte absolute Pfade nur in einer Testkopie anpassen. Mit selbst erzeugten Bildern zusätzlich eine Datenbank anlegen, erneut öffnen und nach einer Änderung aktualisieren. Fehlende, doppelte und unlesbare Bilder getrennt testen.
3. **Mosaik vergleichen.** Für einen kleinen Satz einfarbiger Kacheln Quellbild, Reihenfolge, Kachelmaße, Anzahl, Beschnitt, Überblendung, Mindestabstand und Wiederholungsgrenze festhalten. Erwartete Kacheln und Ausgabegröße prüfen. Historische Beispielbilder zusätzlich visuell vergleichen, soweit Motiv und Einstellungen bekannt sind. Bei unbekannten Parametern dienen sie nur der Orientierung. Für spätere Vergleiche Laufzeit und maximalen Speicherbedarf auf demselben Rechner erfassen.
4. **Fehler und Abbruch prüfen.** Bei leerer Datenbank, einem einzigen Bild, unerfüllbaren Kachelregeln, ungültigem Ziel und Abbruch per Esc oder Fensterkreuz muss der Zustand nachvollziehbar sein. Vorhandene Zieldateien besonders schützen. [NewDatabaseDlg](../newdatabasedlg.cpp) öffnet das Ziel bereits vor dem Aufbau zum Schreiben und entfernt es wieder. Überschreiben und Abbruch deshalb ausschließlich mit entbehrlichen Testdateien prüfen. Den Dialog für ein Ersatzziel im [Render-Thread](../rendermosaicthread.cpp) auf sichere Ausführung im GUI-Thread prüfen.

**Abschlusskriterium** ist ein wiederholbarer Durchlauf von der Installation der Werkzeuge bis zur geöffneten Ausgabedatei. Ein Prüfprotokoll hält für jeden Fall Soll, Ist und Abweichungen fest. Ein möglicher Datenverlust hat Vorrang vor neuen Funktionen.

Für lokale Vergleiche liegen die historische Datenbank und die Referenzbilder unter `MosaicIt-Archiv/snapshots/testdata/`, die Fotos unter `MosaicIt-Archiv/freephotos/`. Git ignoriert das gesamte [lokale Projektarchiv](../README.md#lokales-projektarchiv). Für Tests nur mit Kopien arbeiten.

## Schritt 4 – Optionen für die Modernisierung

| Vorhaben | Woran sich der Nutzen prüfen lässt |
|---|---|
| CMake und Qt 6 | Buildsystem und Qt-Wechsel möglichst getrennt erproben. Anwendung, Übersetzung und Hilfe aus einem frischen Verzeichnis starten. Den Vergleich aus Schritt 3 wiederholen. |
| Datenbank und parallele Bildanalyse | Erst die gemeinsame Bearbeitung der Dateiliste beim Indexieren und die Abbruchlogik prüfen. Danach mit begrenzter Parallelität messen, ob die Analyse schneller wird und Reihenfolge, Farben und Abbruchverhalten erhalten bleiben. |
| Schnellere Farbsuche | Die aktuelle Suche vergleicht je Position die Summe der absoluten RGB-Differenzen. Eine optimierte Suche muss bei Gleichstand dieselbe erste zulässige Kachel wählen und beide Wiederholungsregeln einhalten. Änderungen am Farbmodell separat bewerten. |
| Oberfläche und Export | Mit einer Ergebnisvorschau, einer Dateisuche und wählbarer Ausgabequalität beginnen. Bedienung per Tastatur, deutsche und englische Texte sowie verständliche Fehlerfälle prüfen. Die historischen Wünsche stehen unten. |
| Neue Homepage | Nur geprüfte Inhalte und freigegebene Beispiele verwenden. Alte Downloadziele, Versionsangaben und Systemanforderungen ersetzen. Eine Downloadseite setzt einen überprüften Build und geklärte Lizenzangaben voraus. |

Die Historie enthält bereits Versuche zur Datenbankoptimierung (`ec9a64c`), zum Rendering (`8f3df51`) und zum Kachel-Cache (`2458c17`). Der Rückbau `266bf7c` entfernte wesentliche Teile dieser Arbeiten. Als Vergleichsgrundlage für den aktiven Code dient `1be81f0` vom 5. Januar 2017. Für die frühere Version 1.0 entspricht der Inhalt des archivierten Quellpakets dem Commit `7676ca1`.

## Abgleich der alten Aufgabenliste

Die vier folgenden Tabellen bilden alle 55 Einträge der historischen Aufgabenliste `doc/todo.ods` von 2010 bis 2012 in ihrer ursprünglichen Reihenfolge ab. Die Nummern zählen die Einträge je Blatt ohne Kopfzeile. **Umgesetzt** bezeichnet einen Beleg im Quelltext oder Git-Verlauf. **Historisch** bezieht sich auf damalige Pakete oder Unterlagen. Wo der Befund unsicher ist, steht **Prüfen**. Ein aktueller Laufzeittest steht noch aus.

### Gemeldete Fehler · 4 Einträge

| Nr. | Thema | Befund |
|---|---|---|
| 1 | Falsch einsortiertes Bild | Geklärt. Laut damaliger Analyse trug ein GIF die Endung JPG. Als Testfall für die Bildprüfung behalten. |
| 2 | Keine zulässige Kachel gefunden | Umgesetzt. `8d70689` korrigiert die Hinweise zu Mindestabstand und Wiederholungen. Automatisches Anpassen blieb ein eigener Wunsch. |
| 3 | Verzeichnis als Ausgabedatei | Umgesetzt. `NewDatabaseDlg::buildButtonPressed` und `CreateMosaicDlg::nextBnPressed` prüfen `isDir()`. |
| 4 | Start mit abweichendem Arbeitsverzeichnis | Teilweise. Logo als Qt-Ressource und Übersetzung relativ zum Programmordner. Dialogsymbole verwenden noch relative Pfade. |

### Aufgaben für Version 1.0 · 39 Einträge

| Nr. | Thema | Befund |
|---|---|---|
| 1 | Ersatzziel bei Mosaik-Speicherfehler | Umgesetzt in `22793ff`. Dialog im Render-Thread prüfen. |
| 2 | Ersatzziel bei Datenbank-Speicherfehler | Umgesetzt in `161c4bf`. Verhalten bei vorzeitigem Abbruch prüfen. |
| 3 | Schließen bestätigen | Umgesetzt in `40fdc21` und den `closeEvent`-Methoden. |
| 4 | Mehrfach zugestellte Fortschrittssignale vermeiden | Umgesetzt in `0b88337`. Mehrere Analyseläufe hintereinander prüfen. |
| 5 | Hintergrundarbeit per Esc abbrechen | Umgesetzt in `c3e1327`. Warteschleifen beim Abbruch prüfen. |
| 6 | Programm über die Schaltfläche beenden | Umgesetzt in `dd5d73f`. |
| 7 | Doppelte und fehlende Bilder erkennen | Teilweise. `7f768e1` ergänzt Prüfungen. `indexFiles` startet die Suche und ruft direkt die Dublettenprüfung auf. Reihenfolge prüfen. |
| 8 | Plattformspezifische Pfadtrenner | Umgesetzt in `04d4fd8` mit `QDir::toNativeSeparators`. |
| 9 | Fenstergröße und Position merken | Umgesetzt in `5fdb023` über `QSettings`. |
| 10 | Wiederholungen einer Kachel begrenzen | Umgesetzt in `0b6c798`. |
| 11 | Protokollfenster schreibschützen | Umgesetzt in `2d8ee01`. |
| 12 | Mindestabstand gleicher Kacheln | Umgesetzt in `fe262d2`. |
| 13 | Tabulatorreihenfolge | Umgesetzt in `7f6b739` und `14cdbb7`. |
| 14 | Zuletzt bearbeitete Datenbank merken | Umgesetzt in `9e9852f`. |
| 15 | Standardschaltflächen festlegen | Umgesetzt in `f27f620`. |
| 16 | Letzte Dialogeingaben wiederherstellen | Umgesetzt in `982fdf9`, einschließlich Mosaikoptionen. |
| 17 | Fortschrittsanzeige beim Indexieren verschieben | Umgesetzt in `bffa77d`. |
| 18 | Fehlende Bilder aus der Datenbank entfernen | Umgesetzt in `e56a4e5`. Der Dialog entfernt als ungültig markierte Einträge nach Rückfrage. |
| 19 | Urheber- und Lizenzhinweise im Quelltext | Umgesetzt in `8f2d3b2`. Unterschiedliche Formulierungen vor einer Veröffentlichung klären. |
| 20 | Lizenz im Infofenster | Umgesetzt in `5c56822`. [Infofenster](../aboutdlg.ui) nennt Version 2 oder später, [Dateikopf](../doc/header.txt) nennt Version 2. |
| 21 | Handbuch mit Bildschirmfotos und Lizenz | Umgesetzt in der [deutschen](../doc/end-user/html/ger/overview.html) und [englischen](../doc/end-user/html/engl/overview.html) Hilfe. Angaben vor Neuauflage aktualisieren. |
| 22 | Englische Texte korrigieren | Teilweise. Trotz Überarbeitungen wie `02ffe48` gibt es noch Tippfehler in den Dialogen. |
| 23 | Fenster- und Dialogsymbole | Umgesetzt in `5e5ad08`. Beim Start außerhalb des Programmordners prüfen. |
| 24 | Englischen Begriff „photographic mosaic“ vereinheitlichen | Umgesetzt in `ffa8510`. |
| 25 | Qt Assistant ohne WebKit bauen | Historisch als erledigt vermerkt. Eine reproduzierbare Bauanleitung für diese Variante fehlt. |
| 26 | Handbuch in Qt Assistant einbinden | Umgesetzt. [Hilfsprojekte und Kompilierskript](../doc/end-user/) sind vorhanden. |
| 27 | Hilfe-Schaltfläche im Hauptfenster | Umgesetzt in `ec3039e`. |
| 28 | Hilfe nach Systemsprache starten | Umgesetzt im [Hilfsprogramm](../starthelp/main.cpp) mit deutscher Auswahl und englischem Rückfall. |
| 29 | Linux-Programmsymbol | Verworfen am 7. April 2012. |
| 30 | Linux-Hilfestart einschließlich Hauptfenster | Verworfen am 7. April 2012. Im Hauptfenster ist nur der Windows-Aufruf belegt. |
| 31 | Windows-Programmsymbol | Umgesetzt in `cc25d19`. |
| 32 | Logo entwerfen | Umgesetzt. [Grafikvorlage](../gfx_work/mosaicit_logo3.png) vorhanden. |
| 33 | Hauptfenster mit großem Logo | Umgesetzt in `677db06`, heute über [Qt-Ressource](../res.qrc). |
| 34 | Website gestalten und auf SourceForge bereitstellen | Teilweise belegt. Die [historische Website](../archive/homepage/index.html) liegt vor. Der damalige Upload ist in der Aufgabenliste ungeklärt. |
| 35 | Deutsche Übersetzung | Umgesetzt in `468e4ea`. [Sprachdatei](../mosaicit_de.ts) neu kompilieren und im Programm prüfen. |
| 36 | Lauffähiges Paket mit Abhängigkeiten | Historisch. Das Windows-Paket 1.0 enthält Anwendung, Bibliotheken, Plugins, Übersetzung und Hilfe. |
| 37 | Installationsprogramm, ZIP und Linux-Binärpaket | Als Gesamtaufgabe am 7. April 2012 verworfen. Windows-Installer und ZIP sind im Archiv belegt. |
| 38 | Tests in virtuellen Maschinen | Prüfen. Für XP, Vista, Windows 7 und Ubuntu ist kein Ergebnis in der Liste dokumentiert. Zielplattformen heute neu auswählen. |
| 39 | Beispielmosaike mit Fotodatenbank | Historisch. Die drei freigegebenen [Beispielbilder](../README.md) zeigen das Motiv, das Mosaik und einen Ausschnitt. Die Fotosammlung und die Testdatenbank bleiben privat. |

### Zusätzliche Wünsche · 8 Einträge

| Nr. | Thema | Befund |
|---|---|---|
| 1 | Doxygen-Kommentare | Offen. Zuerst Datenformat und Regeln für die Kachelauswahl erläutern. |
| 2 | Hilfetexte an den Bedienelementen | Offen. Besonders sinnvoll beim Zusammenspiel der beiden Kachelregeln. |
| 3 | Einheitliche Dateiköpfe | Umgesetzt. Überschneidet sich mit Aufgabe 19 für Version 1.0. |
| 4 | Erfolge und Fehler farblich unterscheiden | Offen. Die Protokolle nutzen `appendPlainText`. Meldungen auch ohne Farbe eindeutig halten. |
| 5 | Fertiges Mosaik anzeigen | Offen. [RenderMosaicDlg](../rendermosaicdlg.cpp) meldet bisher den Speicherort. |
| 6 | Verbleibende Zeit schätzen | Offen. Derzeit gibt es Prozentwerte und eine unbestimmte Fortschrittsanzeige. |
| 7 | Bei unlösbaren Kachelregeln automatisch erneut versuchen | Offen. Vor einer Lockerung die konkret geänderten Werte zeigen und bestätigen lassen. |
| 8 | Qt Assistant ohne Phonon und weitere Abhängigkeiten verkleinern | Prüfen. Erst bei Festlegung der künftigen Hilfe entscheiden, ob ein eigener Assistant-Build sinnvoll ist. |

### Ideen für spätere Versionen · 4 Einträge

| Nr. | Thema | Befund |
|---|---|---|
| 1 | Farbverteilung einer Kachel berücksichtigen | Offen. [Bildanalyse](../processimagesthread.cpp) und Kachelauswahl arbeiten mit RGB-Mittelwerten. |
| 2 | Dateinamen im Datenbankeditor suchen | Offen. Die [Dateiliste](../editdatabasedlg.ui) hat kein Suchfeld. |
| 3 | Mehrere Einträge auswählen | Umgesetzt in `1be81f0` für zusammenhängende Bereiche. [Entfernen](../editdatabasedlg.cpp) verarbeitet alle ausgewählten Zeilen. |
| 4 | Ausgabeformat und Kompressionsqualität wählen | Offen. [Dateiauswahl](../createmosaicdlg.cpp) filtert auf JPG, der Speichervorgang verwendet die Standardqualität. |
