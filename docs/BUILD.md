# MosaicIt! unter Windows bauen und prüfen

Der letzte untersuchte Programmstand ist `1be81f0` vom 5. Januar 2017. Die folgenden Schritte rekonstruieren die Windows-Konfiguration aus den Projektdateien. **Ein erfolgreicher Neubau und ein Testlauf stehen noch aus.** Das Repository enthält für diesen Stand keine automatisierte Testsuite.

Für den ersten Versuch eignet sich die Visual-Studio-Lösung, wenn die historische Umgebung verfügbar ist. Das qmake-Projekt enthält noch zwei Verweise auf gelöschten Programmcode. Die [Architektur](ARCHITEKTUR.md) beschreibt den Ablauf und die bekannten Risiken.

## 1. Umgebung prüfen

Die Beispiele verwenden Windows PowerShell ab 5.1 im Projektstamm. Für die Build-Schritte eine **x64-Entwicklerumgebung für Visual Studio 2015** mit C++-Werkzeugen, Windows SDK und passend gebautem Qt einrichten. Eine PowerShell aus der entsprechenden Entwickler-Eingabeaufforderung übernimmt deren Umgebung.

| Bestandteil | Im Projekt hinterlegter Stand |
| --- | --- |
| [MosaicIt.sln](../MosaicIt.sln) und [MosaicIt.vcxproj](../MosaicIt.vcxproj) | Visual Studio 14, Toolset `v140`, `Debug\|x64` und `Release\|x64` |
| Qt | `C:\qt\5.7\msvc2015_64` mit Core, Gui, Widgets sowie `moc`, `uic` und `rcc` |
| [MosaicIt.pro](../MosaicIt.pro) | qmake für die Hauptanwendung. Unter MSVC zusätzlich `nmake` verwenden. |
| Sprache und Hilfe | Qt Linguist-Werkzeuge, für die integrierte Hilfe auch Qt Assistant und die historischen Qt-Help-Generatoren |

Die folgende Prüfung liest die im Suchpfad verfügbaren Werkzeuge und vergleicht die Dateinamen im aktuellen `.pro` mit dem Arbeitsverzeichnis.

```powershell
git rev-parse --short HEAD
Get-Command cl.exe, link.exe, rc.exe, MSBuild.exe, nmake.exe, qmake.exe, moc.exe, uic.exe, rcc.exe |
    Select-Object Name, Source
$files = ((Get-Content .\MosaicIt.pro -Raw) -split '\s+') | Where-Object { $_ -match '\.\w+$' }
$files | Where-Object { -not (Test-Path -LiteralPath $_ -PathType Leaf) }
```

In `1be81f0` fehlen `debug.h` und `debug.cpp` aus `HEADERS` bzw. `SOURCES`. Commit `e498046` entfernte das Protokollfenster. Seine alten Dateien sollten nicht zurückkopiert werden. `gfx_work/mosaicit_logo2.png` und `qt.conf` fehlen ebenfalls, stehen aber nur in `OTHER_FILES`.

## 2. Einen Build-Weg wählen

### Visual Studio mit dem historischen Verzeichnislayout

Die Lösung führt die gelöschten Debug-Dateien nicht auf. Die Bibliotheken stehen mit absoluten Pfaden im Projekt. Die Include-Pfade beginnen mit `..\..\..\qt`. `QTDIR` allein genügt daher bei einer abweichenden Installation nicht. Die zusätzlichen Suchpfade für MySQL und PostgreSQL verweisen auf eine frühere Entwicklungsumgebung. Die Bilddatenbank verwendet Qt-Dateistreams.

```powershell
$env:QTDIR = 'C:\qt\5.7\msvc2015_64'
$env:Path = "$env:QTDIR\bin;$env:Path"
qmake.exe -v
Resolve-Path '..\..\..\qt\5.7\msvc2015_64\include\QtWidgets'
Get-Item "$env:QTDIR\lib\Qt5Widgets.lib"
```

Nur wenn Compiler, Qt-Version, Architektur und Pfade zusammenpassen, die Lösung in einer eigenen Arbeitskopie bauen. MSBuild schreibt dabei unter anderem in `GeneratedFiles`, `x64` und `release`.

```powershell
MSBuild.exe .\MosaicIt.sln /t:Build /p:Configuration=Release /p:Platform=x64
if ($LASTEXITCODE -ne 0) { throw 'MSBuild ist fehlgeschlagen.' }
Get-Item .\release\MosaicIt.exe
```

### qmake in einem separaten Verzeichnis

Für einen ersten Versuch mit einem passenden Qt-5-MSVC-Kit lassen sich die beiden veralteten Einträge nach dem Einlesen des Projekts über `-after` entfernen. Das ändert die Projektdatei auf der Festplatte nicht. Vorher mit `qmake.exe -v` und `Get-Command nmake.exe` die aktive Umgebung prüfen.

```powershell
$project = (Resolve-Path .\MosaicIt.pro).Path
$build = New-Item -ItemType Directory -Path (Join-Path $env:TEMP ('MosaicIt-' + [guid]::NewGuid()))
Push-Location $build.FullName
try {
    qmake.exe $project -after 'HEADERS-=debug.h' 'SOURCES-=debug.cpp'
    if ($LASTEXITCODE -ne 0) { throw 'qmake ist fehlgeschlagen.' }
    nmake.exe release
    if ($LASTEXITCODE -ne 0) { throw 'nmake ist fehlgeschlagen.' }
    Get-ChildItem -Recurse -Filter MosaicIt.exe | Select-Object FullName
} finally {
    Pop-Location
}
```

## 3. Laufzeit, Übersetzung und Hilfe

Für den Test die **neu gebaute** `MosaicIt.exe` in einen leeren Testordner kopieren. Die Qt-Laufzeit aus demselben Kit bereitstellen. Bei dynamischem Qt unter Windows gehören dazu insbesondere die passend gebauten Qt-DLLs, `platforms\qwindows.dll` und JPEG-Unterstützung, üblicherweise `imageformats\qjpeg.dll`. Wenn die Oberfläche startet, aber JPEG-Bilder fehlen, auch das eingebettete Logo und das JPEG-Plugin prüfen.

- **Ressourcen.** Beide Hauptprojekte verwenden [res.qrc](../res.qrc) für `:/mosaicit_logo3.jpg` und [appicon.rc](../appicon.rc) für das Windows-Symbol. Die andere [Ressourcendatei](../res/resources.qrc) definiert `:/icon` für `Window`, ist aber in beiden Hauptprojekten nicht eingebunden. Die `.ui`-Dateien erwarten `ico_src/256_32.png` über einen relativen Pfad. Die Dialogsymbole deshalb auch beim Start aus einem anderen Arbeitsverzeichnis prüfen.
- **Übersetzung.** [main.cpp](../main.cpp) lädt die Qt-Übersetzung aus dem Qt-Übersetzungspfad und die Anwendungsübersetzung neben der EXE anhand der Systemsprache. Aus dem Projektstamm erzeugt `lrelease.exe .\mosaicit_de.ts -qm .\mosaicit_de.qm` die deutsche Binärdatei. Diese neben die Test-EXE kopieren. `lupdate` aktualisiert die bearbeitbare `.ts` und wird für den reinen Build nicht benötigt.
- **Hilfe.** [starthelp/starthelp.pro](../starthelp/starthelp.pro) ist ein eigenes qmake-Projekt. Dafür die obige qmake-Prozedur in einem weiteren leeren Build-Verzeichnis mit diesem Projektpfad und ohne `-after` samt Argumenten wiederholen. Die Hauptanwendung erwartet unter Windows `starthelp.exe`, das Hilfsprogramm wiederum `assistant.exe` im selben Verzeichnis. Dazu kommen die jeweils benötigten Qt-Bibliotheken und Plugins.

Die alten Skripte [lupdate_project.cmd](../lupdate_project.cmd), [lrelease_project.cmd](../lrelease_project.cmd) und [compile.cmd](../doc/end-user/compile.cmd) enthalten feste Pfade wie `C:\qt\2010.02.1\qt\bin` und `D:\mosaicit`. Die Kopierbefehle überschreiben Zieldateien. Für die Hilfe stattdessen in einer separaten Arbeitskopie mit den genannten Generatoren aus dem Projektstamm arbeiten.

```powershell
Get-Command qhelpgenerator.exe, qcollectiongenerator.exe
Push-Location .\doc\end-user
try {
    foreach ($name in 'doc_de', 'docengl') {
        qhelpgenerator.exe "$name.qhp" -o "$name.qch"
        if ($LASTEXITCODE -ne 0) { throw "Fehler bei $name.qhp" }
        qcollectiongenerator.exe "$name.qhcp" -o "$name.qhc"
        if ($LASTEXITCODE -ne 0) { throw "Fehler bei $name.qhcp" }
    }
} finally {
    Pop-Location
}
```

Alle vier Dateien (`.qch` und `.qhc` pro Sprache) in `help` neben der EXE ablegen. [starthelp/main.cpp](../starthelp/main.cpp) sucht auf Deutsch nach `doc_de.qhc`, sonst nach `doc_en.qhc` und bei fehlender Datei nach `docengl.qhc`. Die vorhandene englische Sammlung wird über diesen Rückfall geladen. Ohne die Generatoren sind die [deutsche](../doc/end-user/html/ger/overview.html) und [englische](../doc/end-user/html/engl/overview.html) HTML-Hilfe direkt lesbar.

## 4. Erster kontrollierter Funktionstest

Jeden Durchlauf in einem neuen Testordner durchführen. **Nur neue Zieldateien wählen.** Der Dialog für eine neue Datenbank öffnet die Datei bereits vor dem Einlesen der Bilder zum Schreiben und entfernt sie wieder. Die Dialoge merken sich frühere Pfade und Optionen.

1. In einem Unterordner `kacheln` zwei einfarbige PNGs anlegen, eines rot und eines blau. Außerhalb des Unterordners ein quadratisches PNG mit roter linker und blauer rechter Hälfte vorbereiten.
2. Aus `kacheln` eine neue `test.mib` erstellen. Über „Datenbank bearbeiten“ wieder öffnen. Zwei gültige Einträge mit passenden Vorschauen und mittleren RGB-Werten erwarten.
3. Die Datenbank und das zweifarbige Ausgangsbild auswählen. Als Ziel eine neue `test.jpg` außerhalb von `kacheln` wählen. Seitenverhältnis `1:1`, Kachelgröße `32 × 32`, insgesamt `16` Kacheln und „Alphakanal“ `0 %` einstellen. Mindestabstand und Wiederholungslimit deaktivieren.
4. Die erzeugte Datei in einem zweiten Bildbetrachter öffnen. Erwartet werden **128 × 128 Pixel** mit roter linker und blauer rechter Hälfte. JPEG kann geringe Farbabweichungen erzeugen.
5. Für einen zweiten Lauf das Wiederholungslimit auf einmal pro Bild setzen und einen neuen Zieldateinamen wählen. Zwei Fotos reichen für 16 Plätze dann nicht aus. Erwartet werden eine Fehlermeldung und keine fertige Ausgabe.

Commit, genaue Qt- und Compilerversion, Build-Weg, Warnungen und tatsächliche Testergebnisse festhalten. Sprachwechsel und Hilfestart separat prüfen. Weiterführende Aufgaben stehen in der [Roadmap](ROADMAP.md).
