# Änderungsverlauf

## Unveröffentlicht

- Die Anwendung und `starthelp.exe` mit [CMake](CMakeLists.txt) auf MSVC 2022 und Qt 6.12 für Windows x64 portiert. Ein [Starttest](tests/startup.cpp) prüft das Hauptfenster, die Symbole, die deutsche Übersetzung und beide Handbücher.
- Die Dialogsymbole wie das Logo als Ressourcen eingebettet, den Start von Qt Assistant für Pfade mit Leerzeichen korrigiert und einen lokalen Starter `MosaicIt.cmd` für die Entwicklungsumgebung ergänzt.
- Die Anzahl der Datenbankeinträge im Speicher an die Qt-6-Container angepasst. Vor dem Schreiben prüft MosaicIt!, ob die Anzahl in das bisherige 32-Bit-Feld des MIDB-Formats passt.
- Einen eigenständigen [Umgebungstest für Windows x64](tests/qt-smoke/CMakeLists.txt) hinzugefügt. Er prüft Qt Widgets, Ressourcen und JPEG mit MSVC 2022 und Qt 6.12 in Debug und Release.
- Die historische Homepage mit den drei Beispielbildern unter [archive/homepage](archive/homepage/index.html) aufgenommen. Die Archivfassung enthält Bildbeschreibungen, einen Hinweis auf das Jahr 2010 und keine aktiven externen Links oder persönliche Kontaktadresse.
- Den GPL-v2-Lizenztext aus der ursprünglichen Distribution als [COPYING](COPYING) ergänzt.
- [Build-Anleitung](docs/BUILD.md), [Architekturbeschreibung](docs/ARCHITEKTUR.md) und [Roadmap](docs/ROADMAP.md) erstellt. Die Roadmap ordnet die 55 Einträge der damaligen Aufgabenliste ein.
- Private Bildbestände, lokale Einstellungen und generierte Dateien über [.gitignore](.gitignore) vom normalen Hinzufügen zu Git ausgeschlossen.

Das Lesen und Schreiben historischer Datenbanken mit der neuen Qt-Version steht zur Prüfung aus. Die Versionskennung der Dateien bleibt MIDB 1.0.

## 5. Januar 2017 · Windows-Entwicklungsstand

- `266bf7c` stellte den vollständigen Dateibaum von `261f828` wieder her. Die zwischenzeitlichen Optimierungen sind in der Git-Historie erhalten.
- `52754f2` ergänzte das Visual-Studio-Projekt für MSVC 2015 und x64. `e498046` entfernte das Debug-Fenster.
- `1be81f0` ermöglichte die Auswahl und das Entfernen mehrerer zusammenhängender Einträge im Datenbankeditor.

## Dezember 2014 bis Januar 2015 · Qt 5 und Experimente

- `261f828` passte die Anwendung an Qt 5.4 an.
- `ec9a64c`, `894cb66`, `8f3df51` und `2458c17` überarbeiteten Bilddatenbank, Oberfläche und Rendering. Dazu gehörten die parallele Bildanalyse und ein Cache für Kacheln. Diese Änderungen wurden 2017 zurückgenommen.

## September 2010 · Version 1.0 für Windows

MosaicIt! 1.0 bot den Aufbau und die Bearbeitung von Bilddatenbanken, das Erzeugen von Fotomosaiken und eine deutsch- und englischsprachige Hilfe. Es gab einen Installer und ein ZIP-Paket für Windows.

Alle 109 Dateien des erhaltenen Quellpakets stimmen mit dem Commit [`7676ca1`](https://github.com/seanet7or/mosaicit/commit/7676ca128dbc8faec6c424f72704f6a8e5032871) vom 14. September 2010 überein. Das ist der Referenzstand für die damalige Version. Die Entwicklung begann mit `43a9c7d` am 10. Mai 2010.
