README – Systempraktikum MS02


Programmiersprache: C17
Entwicklungsumgebung: Linux / WSL Ubuntu

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

1. Aufgabenbereich und Zielsetzung

Im Rahmen des zweiten Meilensteins (MS02) umfasst mein Aufgabenbereich die Implementierung folgender Komponenten:

• CleanUp – Verwaltung und Freigabe von Systemressourcen.
• Rules – Implementierung des Reversi-Regelwerks und Validierung von Spielzügen.
• Flips – Umdrehen gegnerischer Spielsteine und Aktualisierung des Spielfeldzustandes.
• Testing – Überprüfung der implementierten Funktionen durch automatisierte Testfälle.
• Makefile – Automatisierung der Kompilierung und Testausführung.

Ziel ist die Entwicklung einer modularen, robusten und erweiterbaren Implementierung, welche die Grundlage für die weitere Entwicklung des Reversi-Clients in MS03 und MS04 bildet.

2. Projektstruktur

cleanUp.h       – Schnittstelle der Ressourcenverwaltung
cleanUp.c       – Implementierung der Ressourcenfreigabe
rules.h         – Schnittstelle des Reversi-Regelwerks
rules.c         – Implementierung der Spielzugvalidierung
flips.h         – Schnittstelle zur Spielfeldveränderung
flips.c         – Implementierung des Umdrehens
test_cleanUp.c  – Testprogramm für die Ressourcenverwaltung
test_rules.c    – Testprogramm für das Regelwerk
test_flips.c    – Testprogramm für das Umdrehen
Makefile        – Automatisierung des Build- und Testprozesses
README          – Technische Projektdokumentation

Die Trennung zwischen Header- und Implementierungsdateien ermöglicht eine übersichtliche Modulstruktur, reduziert unnötige Abhängigkeiten und erleichtert die spätere Integration in das Gesamtprojekt.

3. CleanUp – Ressourcen- und Prozessverwaltung

Das CleanUp-Modul ist für die ordnungsgemäße Freigabe der vom Client verwendeten Systemressourcen verantwortlich.

Da die Architektur des Reversi-Clients auf zwei eigenständigen Prozessen, dem Thinker und dem Connector, basiert, ist eine kontrollierte Ressourcen- und Prozessverwaltung erforderlich.

3.1 Implementierte Funktionen

detachSharedMemory()

Trennt ein Shared-Memory-Segment mithilfe von shmdt() vom virtuellen Adressraum des aufrufenden Prozesses.

removeSharedMemory()

Markiert ein Shared-Memory-Segment mithilfe von shmctl() und IPC_RMID zur Entfernung durch das Betriebssystem.

closeDescriptor()

Schließt nicht mehr benötigte Filedeskriptoren, beispielsweise Sockets oder Pipes.

waitForConnector()

Wartet mithilfe von waitpid() auf die Terminierung des Connector-Prozesses und holt dessen Terminierungsstatus ab. Dadurch wird die Entstehung eines dauerhaft verbleibenden Zombieprozesses verhindert.

3.2 Fehlerbehandlung

Die Rückgabewerte der verwendeten Systemaufrufe werden überprüft. Auftretende Systemfehler werden mithilfe von perror() ausgegeben.

Nach erfolgreicher Ressourcenfreigabe werden die entsprechenden Pointer beziehungsweise Identifikationsnummern zurückgesetzt, um eine versehentliche Wiederverwendung freigegebener Ressourcen zu vermeiden.

4. Rules – Reversi-Regelwerk

Das Rules-Modul implementiert die grundlegenden Spielregeln von Reversi und stellt Funktionen zur Überprüfung gültiger Spielzüge bereit.

4.1 Spielfeldrepräsentation

Das Spielfeld wird durch ein zweidimensionales char-Array mit variabler Zeilen- und Spaltenanzahl repräsentiert.

B – Schwarzer Spielstein
W – Weißer Spielstein
* – Unbesetztes Spielfeld

Diese Darstellung orientiert sich an der Protokolldefinition des Gameservers.

4.2 Koordinatenkonvention

Für die Richtungsvektoren wird das mathematische kartesische Koordinatensystem (dx, dy) verwendet.

Nord:       ( 0,  1)
Nordost:    ( 1,  1)
Ost:        ( 1,  0)
Südost:     ( 1, -1)
Süd:        ( 0, -1)
Südwest:    (-1, -1)
West:       (-1,  0)
Nordwest:   (-1,  1)

Da die Zeilenindizes eines zweidimensionalen C-Arrays von oben nach unten zunehmen, erfolgt die Transformation der kartesischen Richtungsvektoren nach folgender Vorschrift:

r = row - k * dy
c = col + k * dx

Dabei bezeichnet k die Anzahl der Schritte entlang eines Richtungsvektors.

4.3 Implementierte Funktionen

isInsideBoard()

Überprüft, ob sich eine gegebene Koordinate innerhalb der Spielfeldgrenzen befindet. Dadurch werden unzulässige Array-Zugriffe vermieden.

getOpponent()

Bestimmt die gegnerische Spielerfarbe anhand der übergebenen eigenen Spielerfarbe.

countFlips()

Untersucht eine bestimmte Richtung und bestimmt die Anzahl der gegnerischen Spielsteine, die durch einen eigenen Spielstein eingeschlossen werden.

Die Funktion bildet den algorithmischen Kern des Regelwerks und wird sowohl zur Spielzugvalidierung als auch zum Umdrehen der Spielsteine verwendet.

isValidMove()

Überprüft die Gültigkeit eines Spielzugs unter Berücksichtigung aller acht Richtungen.

Ein Spielzug ist genau dann gültig, wenn:

• Die Zielkoordinate innerhalb des Spielfeldes liegt.
• Das Zielfeld unbesetzt ist.
• Mindestens ein gegnerischer Spielstein eingeschlossen wird.
• Die gegnerische Steinreihe durch einen eigenen Spielstein abgeschlossen wird.

Die Überprüfung verändert den aktuellen Spielfeldzustand nicht.

5. Flips – Umdrehen der Spielsteine

Das Flips-Modul implementiert die Aktualisierung des Spielfeldzustandes nach einem gültigen Spielzug.

5.1 Implementierte Funktion

applyMove()

Die Funktion überprüft zunächst die Gültigkeit des übergebenen Spielzugs mithilfe von isValidMove().

Anschließend werden sämtliche acht Richtungen untersucht. Mithilfe von countFlips() wird bestimmt, wie viele gegnerische Spielsteine in der jeweiligen Richtung umgedreht werden müssen.

Nach dem Umdrehen aller eingeschlossenen Spielsteine wird der eigene Spielstein auf dem Zielfeld gesetzt.

5.2 Algorithmischer Ablauf

1. Überprüfung der Spielzugvalidität.
2. Iteration über alle acht Richtungsvektoren.
3. Bestimmung der eingeschlossenen gegnerischen Spielsteine.
4. Transformation der kartesischen Koordinaten in Array-Indizes.
5. Aktualisierung der betroffenen Spielfelder.
6. Platzierung des eigenen Spielsteins.
7. Rückgabe des Ausführungsergebnisses.

Bei einem ungültigen Spielzug wird false zurückgegeben, ohne den ursprünglichen Spielfeldzustand zu verändern.

5.3 Wiederverwendbarkeit

Durch die Wiederverwendung von countFlips() und isValidMove() wird redundanter Quellcode vermieden.

Diese modulare Implementierung ermöglicht insbesondere die spätere Simulation hypothetischer Spielzüge im Rahmen der Spielintelligenz.

6. Makefile – Build-Automatisierung

Für die automatisierte Kompilierung und Testausführung wird GNU Make verwendet.

Die Kompilierung erfolgt mit GCC und folgenden Compileroptionen:

-std=c17     Verwendung des C17-Sprachstandards
-Wall        Aktivierung üblicher Compilerwarnungen
-Wextra      Aktivierung zusätzlicher Compilerwarnungen
-Werror      Behandlung von Warnungen als Fehler
-g           Erzeugung von Debugging-Informationen

6.1 Verfügbare Makefile-Ziele

make

Kompiliert alle implementierten Testprogramme.

make rules

Kompiliert das Testprogramm für das Regelwerk.

make flips

Kompiliert das Testprogramm für das Umdrehen der Spielsteine.

make test_cleanUp

Kompiliert das Testprogramm für die Ressourcenverwaltung.

make test-rules

Kompiliert und überprüft das Regelwerk.

make test-flips

Kompiliert und überprüft das Umdrehen der Spielsteine.

make test-cleanup

Kompiliert und überprüft die Ressourcenverwaltung.

make test

Führt sämtliche Testprogramme aus.

make clean

Entfernt generierte Objektdateien und ausführbare Testprogramme.

make clean && make test

Führt eine vollständige Neukompilierung mit anschließender Testausführung durch.

7. Testing und Qualitätssicherung

Zur Überprüfung der funktionalen Korrektheit wurden separate Testprogramme entwickelt. Die automatisierten Tests basieren auf der Standardbibliothek assert.h.

7.1 Regelwerk

Überprüft werden insbesondere:

• Koordinaten außerhalb des Spielfeldes.
• Bereits belegte Spielfelder.
• Fehlende gegnerische Nachbarsteine.
• Gültige und ungültige Spielzüge.
• Korrekte Aktualisierung des Spielfeldzustandes.
• Unveränderter Speicherinhalt bei ungültigen Spielzügen.

7.2 Umdrehen der Spielsteine

Folgende sieben Testfälle wurden erfolgreich ausgeführt:

Test 1: Spielfeldinitialisierung – BESTANDEN
Test 2: Umdrehen eines Spielsteins – BESTANDEN
Test 3: Ungültigen Spielzug verhindern – BESTANDEN
Test 4: Umdrehen in allen acht Richtungen – BESTANDEN
Test 5: Umdrehen mehrerer Spielsteine – BESTANDEN
Test 6: Spielzug des weißen Spielers – BESTANDEN
Test 7: Überprüfung der Spielfeldgrenzen – BESTANDEN

Testergebnis: 7/7

7.3 Ressourcenverwaltung

Zur Überprüfung der Ressourcenfreigabe werden die Systemwerkzeuge ipcs und Valgrind eingesetzt beziehungsweise für die abschließende Prüfung vorgesehen.

Shared-Memory-Segmente überprüfen:

ipcs -m

Speicherfehler und Memory Leaks überprüfen:

valgrind --leak-check=full --show-leak-kinds=all --trace-children=yes ./test_cleanUp

8. Entwicklungsstand

CleanUp:
Implementiert; abschließende Ressourcen- und Integrationstests ausstehend.

Rules:
Implementiert; abschließende Ausführung der vollständigen Regelwerk-Tests ausstehend.

Flips:
Implementiert und erfolgreich durch sieben automatisierte Testfälle überprüft.

Makefile:
Für die modulbezogene Kompilierung und Testausführung vorgesehen.

Die abschließende Integration in den vollständigen Reversi-Client erfolgt in Abstimmung mit den übrigen Gruppenmitgliedern.

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
Systempraktikum – Reversi-Client
LMU München | Gruppe 3 | WS 2026/27
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━