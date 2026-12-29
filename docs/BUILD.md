# MosaicIt! unter Windows bauen und prüfen

## Geprüfte Windows-x64-Umgebung

Am 29. Dezember 2026 wurden MosaicIt! und der eigenständige [Qt-Umgebungstest](../tests/qt-smoke/CMakeLists.txt) auf Windows 11 Pro x64 in Debug und Release gebaut und gestartet. Für die Anwendung ist die [CMakeLists.txt im Projektstamm](../CMakeLists.txt) maßgeblich. Die früheren Qt-5-Projekte bleiben als Referenz erhalten.

| Werkzeug | Geprüfte Version und Ort auf der Entwicklungs-VM |
| --- | --- |
| Visual Studio Build Tools 2022 | 17.14.47 unter `C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools` |
| MSVC v143 | Toolset 14.44.35207, Compiler 19.44.35230, Host und Ziel x64 |
| Windows 11 SDK | `C:\Program Files (x86)\Windows Kits\10`, ausgewählte Version `10.0.26100.0` |
| CMake, CTest und Ninja | CMake/CTest 3.31.6-msvc6 und Ninja 1.12.1 unter `Common7\IDE\CommonExtensions\Microsoft\CMake` in den Build Tools |
| Qt Desktop | 6.12.1, MSVC 2022 x64 unter `C:\development\tools\Qt\6.12.1\msvc2022_64` |
| Qt Creator | 21.0.1 unter `C:\development\tools\Qt\Tools\QtCreator\bin\qtcreator.exe` |
| Qt-Werkzeuge | Designer, Linguist, Assistant, `lrelease`, `qhelpgenerator` und `windeployqt` im Verzeichnis `bin` des Desktop-SDK |

Die [Build Tools](https://learn.microsoft.com/en-us/visualstudio/install/workload-component-id-vs-build-tools?view=vs-2022) enthalten die C++-Desktopwerkzeuge, den Compiler für x64/x86, die CMake-Komponente und das Windows SDK. Qt und Qt Creator stammen aus den offiziellen [Qt-Binärpaketen für MSVC x64](https://download.qt.io/online/qtsdkrepository/windows_x86/desktop/qt6_6121/qt6_6121_msvc2022_64/qt.qt6.6121.win64_msvc2022_64/) und den [Creator-Paketen](https://download.qt.io/online/qtsdkrepository/windows_x86/desktop/tools_qtcreator_gui/qt.tools.qtcreator_gui/). Die Archive wurden mit SHA-256 geprüft und direkt entpackt. Updates erfolgen manuell. Das Qt Maintenance Tool verwaltet diese Installation nicht.

### Umgebung aktivieren

Im Windows-Startmenü unter **Qt 6.12.1 (MSVC 2022 x64)** die Konsole **MosaicIt x64** öffnen. Alternativ aus PowerShell eine eigene Eingabeaufforderung starten.

```powershell
cmd.exe /d /k C:\development\tools\Qt\MosaicIt-x64.cmd
```

Dieses lokale Skript lädt `VsDevCmd.bat` für x64 und setzt `QTDIR`, `CMAKE_PREFIX_PATH` und `PATH` nur in dieser Sitzung. Der globale Suchpfad und die Android-Werkzeuge bleiben unverändert. In Qt Creator ist das Kit **Desktop Qt 6.12.1 MSVC2022 64bit** mit Ninja und dem CMake der Build Tools registriert. Seine Erkennung wurde mit einem frischen Profil geprüft.

Auf anderen Rechnern eine x64-Entwicklerkonsole für Visual Studio 2022 mit CMake ab 3.25 und Ninja verwenden. `CMAKE_PREFIX_PATH` auf das Verzeichnis des passenden Qt-6.12-Desktop-Kits setzen. Für die Anwendung und die Tests werden Core, Gui, Widgets, Test, Help, LinguistTools und ToolsTools mit `qhelpgenerator` sowie Qt Assistant benötigt.

## MosaicIt! bauen und starten

Im Projektstamm in der aktivierten Eingabeaufforderung ausführen. CMake verlangt Windows, MSVC v143, x64 und Qt 6.12.x. Der Build verwendet C++17. Die Tests brauchen eine interaktive Windows-Sitzung.

```bat
cmake -S . -B build\qt6-x64 -G "Ninja Multi-Config"
cmake --build build\qt6-x64 --config Release --parallel 2
ctest --test-dir build\qt6-x64 -C Release --output-on-failure
cmake --build build\qt6-x64 --config Debug --parallel 2
ctest --test-dir build\qt6-x64 -C Debug --output-on-failure
```

Zum Starten im Explorer `build\qt6-x64\bin\Release\MosaicIt.cmd` doppelt anklicken. Der generierte Starter ergänzt den Pfad zum Qt-Kit für diesen Programmstart. In der aktivierten Konsole kann man auch direkt `build\qt6-x64\bin\Release\MosaicIt.exe` ausführen. Für Debug im Pfad `Release` durch `Debug` ersetzen.

### Was zum Entwicklungsbuild gehört

- **Oberfläche.** CMake erzeugt Code für die zehn Formulare und die Qt-Metaobjekte. Logo und Fenstersymbole sind eingebettet. Die Windows-EXE-Dateien erhalten zusätzlich ihr Symbol über den Ressourcencompiler.
- **Übersetzung.** `lrelease` erzeugt `mosaicit_de.qm` neben der Anwendung. Die Anwendung lädt sie bei deutscher Systemsprache. Englische Texte sind im Programm enthalten. Die Standarddialoge verwenden `qtbase` aus dem Übersetzungsverzeichnis des Qt-Kits.
- **Handbücher.** [Manuals.cmake](../cmake/Manuals.cmake) erzeugt aus den historischen Quellen mit `qhelpgenerator` je eine `.qch` und `.qhc` für Deutsch und Englisch. Die Paare bleiben zusammen in `help\` neben der EXE. [starthelp.exe](../starthelp/main.cpp) sucht auf deutschen Systemen zuerst nach `doc_de`, sonst nach `docengl`. Qt Assistant kann neben dem Helfer oder im Qt-Kit liegen.
- **Laufzeit.** Die Entwicklungsumgebung liefert Qt-DLLs und Plugins. Benötigt werden insbesondere die Windows-Plattform, JPEG und für Qt Help der SQLite-Treiber, jeweils passend zur Konfiguration. Zum Verteilen auf einen Rechner ohne SDK muss die Laufzeit gesondert paketiert und getestet werden.

### Prüfergebnisse für Schritt 3.2

Der [Starttest](../tests/startup.cpp) läuft in einem anderen Arbeitsverzeichnis mit Leerzeichen und eigenen temporären Einstellungen. Er öffnet das originale Hauptfenster, prüft Logo, Symbol und englische Schaltflächen, lädt Deutsch und schließt das Fenster über „Beenden“. Er liest aus beiden Hilfesammlungen die Startseite, das Stylesheet und das Logo. Die Protokolle stehen unter `build\qt6-x64\Working directory with spaces\startup-Release.txt` und `startup-Debug.txt`.

Auf der VM bestanden beide Konfigurationen den Starttest. Zusätzlich wurde MosaicIt! in Debug und Release über `MosaicIt.cmd` gestartet. Alle sechs Schaltflächen erschienen auf Deutsch. „Hilfe“ öffnete die deutsche Startseite im Qt Assistant. `dumpbin /headers` bestätigte `8664 machine (x64)` und das Windows-GUI-Subsystem für `MosaicIt.exe` und `starthelp.exe`. Eine absichtlich gewählte Win32-Konfiguration wurde von CMake abgewiesen.

Ein frischer Release-Build aus den Git-Dateien bestand denselben Test. Auch der direkte Start mit Leerzeichen in Quell-, Build- und Arbeitsverzeichnis funktionierte. In einer separaten Kopie ohne `mosaicit_de.qm` und ohne deutsche Hilfesammlung erschienen die sechs Schaltflächen auf Englisch. „Help“ öffnete das englische Handbuch.

Die [Prüfung mit Bilddatenbanken und Mosaiken](#erster-kontrollierter-funktionstest-der-anwendung-nach-dem-portieren) steht noch aus. **Ausschließlich mit Kopien und neuen Zieldateien arbeiten.**

## Separaten Umgebungstest aus Schritt 3.1 wiederholen

Die folgenden Befehle im Projektstamm in der aktivierten Konsole ausführen. Für beide Tests wird eine interaktive Windows-Sitzung benötigt. Das Fenster schließt sich selbst.

```bat
cmake -S tests\qt-smoke -B build\qt-smoke -G "Ninja Multi-Config"
cmake --build build\qt-smoke --config Release --parallel 2
ctest --test-dir build\qt-smoke -C Release -V
cmake --build build\qt-smoke --config Debug --parallel 2
ctest --test-dir build\qt-smoke -C Debug -V
```

Erwartet werden pro Konfiguration `QPA=windows`, `PASS phase31_smoke` und ein bestandener CTest. Der [Testcode](../tests/qt-smoke/main.cpp) prüft die x64-Architektur, die Qt-Laufzeit, die erzeugte Oberfläche, Metaobjekte und Ressourcen, die Anzeige auf einem Monitor sowie einen JPEG-Schreib- und Lesetest mit zwei Farbproben. Mit `dumpbin /headers` wurde für beide EXE-Dateien `8664 machine (x64)` bestätigt.

### Weitere Ergebnisse der Erstprüfung auf der VM

- `uic` verarbeitete alle zehn vorhandenen Dialoge, `rcc` die Logo-Ressource und `rc.exe` das Windows-Symbol.
- `lrelease` erzeugte 192 abgeschlossene Übersetzungen. `qhelpgenerator` erzeugte aus Kopien der deutschen und englischen Hilfsprojekte je eine `.qch` und eine `.qhc`.
- Das Release-Testprogramm startete nach `windeployqt --release --no-compiler-runtime --no-translations` auch mit einem auf die Windows-Systemverzeichnisse beschränkten Suchpfad. Die MSVC-Laufzeit war bereits installiert. Ein Test auf einem separaten Zielrechner steht aus.
- CMake meldete fehlende optionale Vulkan-Header. Der Widgets-Test lief ohne Vulkan.

### Fehler C1902 in einer eingeschränkten Build-Umgebung

Bei der ersten Compilerprüfung in einer Sandbox scheiterte der MSVC-Programmdatenbank-Manager mit C1902. Der reguläre Build in der Windows-Entwicklungsumgebung lief durch. In der Sandbox gelang der x64-Debug-Build mit eingebetteten Debug-Informationen in einem eigenen Build-Verzeichnis.

```bat
cmake -S tests\qt-smoke -B build\qt-smoke-embedded -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_MSVC_DEBUG_INFORMATION_FORMAT=Embedded
cmake --build build\qt-smoke-embedded --parallel 2
```

## Historische Projektdateien für Qt 5

Dieser Abschnitt rekonstruiert den Stand `1be81f0` vom 5. Januar 2017. Alle folgenden Angaben zu Qt 5, Hilfepfaden und GUI-Ressourcen beziehen sich auf eine separate Arbeitskopie dieses Commits mit historischer Umgebung. Auf der aktuellen VM ist Qt 6 eingerichtet.

Für den ersten Versuch eignet sich die Visual-Studio-Lösung, wenn die historische Umgebung verfügbar ist. Das qmake-Projekt enthält noch zwei Verweise auf gelöschten Programmcode. Die [Architektur](ARCHITEKTUR.md) beschreibt den Ablauf und die bekannten Risiken.

### 1. Historische Umgebung prüfen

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

### 2. Einen historischen Build-Weg wählen

#### Visual Studio mit dem historischen Verzeichnislayout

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

#### qmake in einem separaten Verzeichnis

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

### 3. Historische Laufzeit, Übersetzung und Hilfe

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

## Erster kontrollierter Funktionstest der Anwendung nach dem Portieren

Jeden Durchlauf in einem neuen Testordner durchführen. **Nur neue Zieldateien wählen.** Der Dialog für eine neue Datenbank öffnet die Datei bereits vor dem Einlesen der Bilder zum Schreiben und entfernt sie wieder. Die Dialoge merken sich frühere Pfade und Optionen.

1. In einem Unterordner `kacheln` zwei einfarbige PNGs anlegen, eines rot und eines blau. Außerhalb des Unterordners ein quadratisches PNG mit roter linker und blauer rechter Hälfte vorbereiten.
2. Aus `kacheln` eine neue `test.mib` erstellen. Über „Datenbank bearbeiten“ wieder öffnen. Zwei gültige Einträge mit passenden Vorschauen und mittleren RGB-Werten erwarten.
3. Die Datenbank und das zweifarbige Ausgangsbild auswählen. Als Ziel eine neue `test.jpg` außerhalb von `kacheln` wählen. Seitenverhältnis `1:1`, Kachelgröße `32 × 32`, insgesamt `16` Kacheln und „Alphakanal“ `0 %` einstellen. Mindestabstand und Wiederholungslimit deaktivieren.
4. Die erzeugte Datei in einem zweiten Bildbetrachter öffnen. Erwartet werden **128 × 128 Pixel** mit roter linker und blauer rechter Hälfte. JPEG kann geringe Farbabweichungen erzeugen.
5. Für einen zweiten Lauf das Wiederholungslimit auf einmal pro Bild setzen und einen neuen Zieldateinamen wählen. Zwei Fotos reichen für 16 Plätze dann nicht aus. Erwartet werden eine Fehlermeldung und keine fertige Ausgabe.

Commit, genaue Qt- und Compilerversion, Build-Weg, Warnungen und tatsächliche Testergebnisse festhalten. Sprachwechsel und Hilfestart separat prüfen. Weiterführende Aufgaben stehen in der [Roadmap](ROADMAP.md).
