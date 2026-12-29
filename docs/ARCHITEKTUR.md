# Vom Fotoordner zum Mosaik

MosaicIt! ist eine lokale C++-Anwendung mit Qt Widgets. Sie analysiert die Fotos in einem Ordner und speichert deren Eigenschaften in einer `.mib`-Datei. Beim Rendern sucht sie für jedes Feld eines Ausgangsbildes das farblich passendste Foto und lädt es von seinem ursprünglichen Pfad. **Die Datenbank enthält keine Kopien der Bilder.** Nach dem Verschieben der Fotos müssen die Einträge angepasst oder neu angelegt werden.

Die Qt-6-Portierung baut auf dem Quellstand `1be81f0` auf. [Build und Funktionstest](BUILD.md) beschreiben den Einstieg unter Windows.

## Einstieg und Zuständigkeiten

[main.cpp](../main.cpp) erzeugt die `QApplication`, installiert die Übersetzer und initialisiert [AppSettings](../appsettings.cpp). Die Anwendung verwendet `QSettings` unter der Organisation `mosaicit.de` und dem Namen `MosaicIt`. Die Dialoge speichern dort unter anderem Fensterposition, zuletzt verwendete Pfade und Renderoptionen. Schlägt das Anlegen des Einstellungsverzeichnisses fehl, endet `main` mit Code 2.

[MainWindow](../mainwindow.cpp) steuert den Ablauf über modale Dialoge. Die `.ui`-Dateien beschreiben die Oberfläche. Die gleichnamigen C++-Klassen übernehmen Eingabeprüfung und Ablaufsteuerung.

Logo und Fenstersymbole sind Qt-Ressourcen. Die deutsche Übersetzung liegt neben der Anwendung. Für die Hilfe startet das Hauptfenster [starthelp.exe](../starthelp/main.cpp) aus dem Programmordner. Der Helfer wählt die Sammlung in `help/` und öffnet sie im Qt Assistant.

| Vorgang | Einstieg in den Code | Aufgabe |
| --- | --- | --- |
| Datenbank erstellen | [NewDatabaseDlg](../newdatabasedlg.cpp) und [BuildDatabaseDlg](../builddatabasedlg.cpp) | Zielpfad und Quellordner auswählen, Indexierung und Analyse starten, Datenbank schreiben |
| Datenbank bearbeiten | [EditDatabaseDlg](../editdatabasedlg.cpp), [IndexDirDlg](../indexdirdlg.cpp) und [UpdateDatabaseDlg](../updatedatabasedlg.cpp) | Dateien oder Ordner ergänzen, Einträge prüfen und entfernen, geänderte Bilder analysieren |
| Mosaik vorbereiten | [CreateMosaicDlg](../createmosaicdlg.cpp) und [MosaicDetailsDlg](../mosaicdetailsdlg.cpp) | Datenbank, Ausgangsbild und Ausgabepfad wählen, Vorschau, Raster und Wiederholungsregeln einstellen |
| Mosaik erzeugen | [RenderMosaicDlg](../rendermosaicdlg.cpp) und [RenderMosaicThread](../rendermosaicthread.cpp) | Fortschritt und Fehler anzeigen, Kacheln auswählen, zeichnen und speichern |

Beim Bearbeiten löscht `removeEntry` den Datenbankeintrag aus dem Speicher. Die Bilddatei bleibt erhalten. Der Schließen-Button des Editors bietet das Speichern an. Beim Schließen über das Fenster oder mit Escape fragt der Editor nach dem Verwerfen der Änderungen.

## Bildanalyse und Datenbank

[PictureDatabase](../picturedatabase.cpp) verwaltet einen `QVector<PictureInfo*>` und zwei Arbeitsthreads. Der Dialog erhält Fortschritt und Abschluss über Qt-Signale. Die Containergröße ist unter Qt 6 auf x64 ein `qsizetype`. Vor dem Öffnen einer Ausgabedatei prüft `toFile`, ob die Anzahl ins Feld `quint32` passt. Viele Schleifen und Einzelzugriffe verwenden weiterhin `int`.

1. [IndexFilesThread](../indexfilesthread.cpp) sucht auf Wunsch rekursiv nach `*.jpg`, `*.jpeg`, `*.png` und `*.bmp`. Jeder Treffer erhält einen bereinigten Pfad mit den Trennzeichen des Systems. Die Dateiauswahl für einzelne Bilder führt zusätzlich XPM auf und verwendet einen anderen Filter.
2. [ProcessImagesThread](../processimagesthread.cpp) liest die Fotos nacheinander mit `QImage`. Für jedes Bild summiert die Analyse die RGB-Komponenten aller Pixel und teilt die drei Summen ganzzahlig durch die Pixelzahl. Fehlende oder unlesbare Bilder erhalten eine Ungültig-Markierung.
3. Für bereits analysierte Bilder dient der letzte Änderungszeitpunkt als Kriterium zum Überspringen. Eine Änderung bei identischem Zeitstempel kann unentdeckt bleiben. Neue Dateien in einem Ordner gelangen über das erneute Hinzufügen des Ordners in den Index.

### Binärformat `.mib`

[PictureDatabase::toFile und fromFile](../picturedatabase.cpp) schreiben und lesen den Kopf über `QDataStream`. Danach folgen unmittelbar die Einträge aus [PictureInfo::toStream und fromStream](../pictureinfo.cpp). Die Reihenfolge ist für ein Lesewerkzeug entscheidend.

| Teil | Felder in Schreibreihenfolge |
| --- | --- |
| Kennung und Formatversion | `quint32 0x4D494442` (ASCII `MIDB`), `quint32 1`, `quint32 0` |
| Weitere Kopfdaten | `QString` Datenbankname, `quint32` Anzahl der Einträge |
| Pro Eintrag | Blau (`unsigned char`), Dateipfad (`QString`), Grün (`unsigned char`), Höhe (`int`), Änderungszeit (`QDateTime`), analysiert (`bool`), Rot (`unsigned char`), gültig (`bool`), Breite (`int`) |

Beim Anlegen dient der gewählte Datenbankpfad als Name. Beim Laden wird der Name nur in eine lokale Variable eingelesen. Nach erneutem Speichern kann dieses Feld daher leer sein. Da auch die Einträge lokale Pfade enthalten, können Datenbanken persönliche Verzeichnisnamen preisgeben.

Die Versionsangabe `1.0` im Kopf gehört zum Anwendungsformat. Der Code setzt keine explizite `QDataStream`-Version. Insbesondere `QDateTime` muss beim Wechsel der Qt-Version mit Beispieldateien geprüft werden. Der Leser prüft aktuell die Kennung, übernimmt die Eintragszahl aber ohne Plausibilitätsgrenze und wertet weder Versionsfelder noch Streamstatus aus. Eine gültige Kennung allein belegt daher keine erfolgreiche Übernahme aller Einträge.

## Kachelauswahl und Ausgabe

Der eigentliche Algorithmus steht in [RenderMosaicThread::run](../rendermosaicthread.cpp).

1. **Raster berechnen.** Der Faktor `f` ist `(Kachelhöhe / Kachelbreite) × (Bildbreite / Bildhöhe)`. Die Zeilenzahl ist `qRound(sqrt(Wunschzahl / f))`. Die Spaltenzahl entsteht durch ganzzahlige Division der Wunschzahl durch die Zeilenzahl. Die tatsächliche Kachelzahl kann deshalb kleiner als der eingestellte Wert sein.
2. **Zielfarben ermitteln.** Das Ausgangsbild wird mit `Qt::SmoothTransformation` auf einen Pixel pro Rasterfeld verkleinert. Das Programm bearbeitet die Felder spaltenweise von oben nach unten.
3. **Foto wählen.** Für jedes Feld durchläuft der Renderer alle gültigen, analysierten Einträge. Er minimiert `abs(ΔR) + abs(ΔG) + abs(ΔB)`. Bei gleichem Abstand bleibt der zuerst gefundene zulässige Eintrag erhalten. Optional gelten ein euklidischer Mindestabstand in Rasterfeldern und eine Obergrenze für die Verwendung desselben Eintrags. Bleibt kein Kandidat übrig, bricht das Rendering mit einer Meldung ab.
4. **Zeichnen.** Der Renderer lädt die gewählte Datei erneut, schneidet sie auf Wunsch mittig zu und skaliert sie auf die Kachelgröße. `QPainter` zeichnet die Kacheln in ein `QImage` im Format `ARGB32`. Die Einstellung „Alphakanal“ steuert die Deckkraft des anschließend darübergezeichneten Ausgangsbildes.
5. **Speichern.** Die Ausgabe misst `Spalten × Kachelbreite` mal `Zeilen × Kachelhöhe` Pixel. Der Dateidialog bietet JPEG an. `QImage::save` erhält den Zielpfad ohne fest vorgegebenen Encoder, sodass Endung und verfügbare Bildformate der Qt-Installation relevant sind.

## Risiken für die Weiterentwicklung

Die folgenden Befunde stammen aus dem Code. Sie sind Ansatzpunkte für Tests und Reparaturen.

| Priorität | Beobachtung | Erste Prüfung |
| --- | --- | --- |
| Daten erhalten | `NewDatabaseDlg::buildButtonPressed` öffnet und entfernt die Zieldatei für einen Schreibtest. `PictureDatabase::toFile` schreibt direkt in die Zieldatei. | Nur Wegwerfkopien verwenden. Bei Abbruch und Schreibfehlern prüfen, ob eine vorherige Datei erhalten bleibt. |
| Speicher und Grenzen | `RenderMosaicThread::run` reserviert die Kachelkarte mit `new[]`, gibt sie mit `delete` frei und verlässt die Funktion an mehreren Stellen vor der Freigabe. Bei extremen Seitenverhältnissen kann die Zeilenzahl auf null runden. | Vor großen Läufen Dimensionsberechnung, Speichergrenzen, Abbruch und Fehlerpfade absichern. Das Ausgabebild allein benötigt ungefähr vier Byte pro Pixel. |
| Parallelität | `PictureDatabase::indexFiles` startet die Indexierung und ruft direkt danach `removeDoubleFiles` auf demselben Vektor auf. Abbruchpfade warten in Schleifen. Der Renderer öffnet bei Schreibfehlern Dialoge aus seinem Arbeitsthread. | Einfügen, Abbrechen und Fehler beim Speichern getrennt prüfen. Zugriffe auf die Bildliste koordinieren und Dialoge im GUI-Thread behandeln. |
| Kleine Datenbanken | `ProcessImagesThread::run` teilt die Fortschrittszahl durch `Anzahl - 1`. Bei einem Bild ist der Nenner null. | Leeren Ordner, genau ein Bild und mehrere Bilder als eigene Fälle erfassen. |
| Laufzeit | Bei `K` Rasterfeldern und `N` Fotos gibt es bis zu `K × N` Farbvergleiche. Wiederholungsprüfungen durchsuchen zusätzlich die gesamte Kachelkarte. Dieselbe Datei wird bei jeder Verwendung neu geladen. | Bildanalyse, Kandidatensuche und Dekodierung getrennt messen. |

## Frühere Ansätze in Git

Commit `2458c17` enthält unter anderem einen Kachelcache, eine parallelisierte Bildanalyse und eine andere Oberfläche. `266bf7c` setzte den Dateibaum auf den Stand von `261f828` zurück. Die Unterschiede lassen sich ohne Wechsel der Arbeitskopie untersuchen.

```powershell
git diff --stat 261f828 266bf7c
git diff --stat 261f828 2458c17
git show 2458c17:database_workers/databaseworkmanager.cpp
git show 2458c17:rendermosaicthread.cpp
```

Der erste Vergleich sollte leer bleiben. Die historischen Implementierungen eignen sich zum gezielten Vergleich, sobald ein Referenztest für den aktuellen Ablauf vorliegt. Die [Roadmap](ROADMAP.md) bündelt die nächsten Schritte.
