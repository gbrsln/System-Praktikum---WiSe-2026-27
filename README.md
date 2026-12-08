SYSTEMPRAKTIKUM – MS02-Teil-A

CleanUp, Regelwerk und Umdrehen

LMU München
Wintersemester 2026/27
Gruppe 3
Verantwortlich: Zexi Gabriel Wang


1. Aufgabenbereich

Dieses Modul umfasst die Ressourcenfreigabe des Reversi-Clients sowie die grundlegende Spiellogik zur Validierung und Ausführung von Spielzügen.

CleanUp:
Freigabe von Shared-Memory-Segmenten, Schließen von Filedeskriptoren und Abholen des Terminierungsstatus des Connectors.

Regelwerk:
Überprüfung der Spielfeldgrenzen und der Gültigkeit von Spielzügen.

Umdrehen:
Setzen eigener Spielsteine und Umdrehen eingeschlossener gegnerischer Spielsteine in allen acht Richtungen.

Die Ressourcenfreigabe gehört zu den Aufgaben 2 und 3 von MS02. Das Regelwerk und das Umdrehen dienen als gruppeninterne Vorbereitung für die spätere Implementierung der Spielintelligenz.


2. Dateistruktur

cleanUp.h: Schnittstelle der Ressourcenfreigabe.

cleanUp.c: Implementierung der Ressourcenfreigabe.

rules.h: Schnittstelle des Regelwerks und Definition der Richtungsvektoren.

rules.c: Implementierung der Spielzugvalidierung.

flips.h: Schnittstelle zur Ausführung gültiger Spielzüge.

flips.c: Implementierung des Setzens und Umdrehens von Spielsteinen.

test_cleanUp.c: Unit-Tests für die Ressourcen- und Prozessverwaltung.

test_rules.c: Unit-Tests für das Regelwerk.

test_flips.c: Unit-Tests für das Umdrehen der Spielsteine.

Makefile: Automatisierung der Kompilierung, Testausführung und Ressourcenprüfung.

README.md: Dokumentation der Implementierung.


3. CleanUp und Ressourcenverwaltung

Die CleanUp-Implementierung dient der kontrollierten Freigabe der während der Programmausführung verwendeten Systemressourcen.

3.1 detachSharedMemory()

Diese Funktion trennt ein Shared-Memory-Segment mithilfe von shmdt() vom Adressraum des aktuellen Prozesses.

Nach erfolgreicher Ausführung wird der übergebene Pointer auf NULL gesetzt.

3.2 removeSharedMemory()

Diese Funktion markiert ein Shared-Memory-Segment mithilfe von shmctl() und IPC_RMID zur Entfernung.

Nach erfolgreicher Ausführung wird die entsprechende Shared-Memory-ID auf -1 gesetzt. Dadurch wird verhindert, dass dasselbe Segment erneut zur Entfernung markiert wird.

Das Segment wird endgültig freigegeben, sobald keine Prozesse mehr mit diesem Segment verbunden sind.

3.3 closeDescriptor()

Diese Funktion schließt einen gültigen Filedeskriptor mithilfe des Systemaufrufs close().

Sie kann sowohl für Sockets als auch für Pipe-Enden verwendet werden.

Der Filedeskriptor wird auf -1 gesetzt, um ein erneutes Schließen über dieselbe Variable zu verhindern.

Der Funktionsname wurde zwischen cleanUp.h und cleanUp.c vereinheitlicht, damit keine Linkerfehler aufgrund unterschiedlicher Funktionsnamen entstehen.

3.4 closeFileDescriptor()

Diese Funktion dient ausschließlich der Kompatibilität mit bisherigen Funktionsaufrufen.

Intern wird closeDescriptor() aufgerufen.

3.5 waitForConnector()

Diese Funktion verwendet waitpid(), um auf die Terminierung des Connector-Prozesses zu warten und dessen Terminierungsstatus abzuholen.

Unterbrechungen durch Signale werden berücksichtigt. Bei einer angeforderten Programmbeendigung muss der Aufrufer gegebenenfalls die Terminierung und das abschließende Abholen des Kindprozesses sicherstellen.

3.6 installCleanupSignals()

Diese Funktion registriert Signalhandler für SIGINT und SIGTERM mithilfe von sigaction().

SIGINT wird beispielsweise durch Ctrl-C ausgelöst.

Der Signalhandler führt keine direkte Ressourcenfreigabe durch, sondern setzt lediglich das globale Signalflag shutdownRequested.

3.7 cleanupRequested()

Diese Funktion überprüft, ob eine kontrollierte Programmbeendigung angefordert wurde.

Die eigentliche Ressourcenfreigabe erfolgt außerhalb des Signalhandlers.

3.8 removeRemainingSegments()

Diese Funktion überprüft die übergebenen Shared-Memory-IDs und markiert sämtliche noch gültigen Segmente zur Entfernung.

Bereits entfernte Segmente mit der ID -1 werden übersprungen.


4. Reihenfolge der Shared-Memory-Freigabe

Die Ressourcenfreigabe erfolgt nach folgender vorgesehener Reihenfolge:

4.1 Das Hauptsegment wird vor fork() erzeugt und angebunden.

4.2 Nach erfolgreicher Ausführung von fork() wird das Hauptsegment mithilfe von IPC_RMID zur Entfernung markiert.

4.3 Der Thinker bindet das Spielersegment an.

4.4 Nach erfolgreicher Anbindung wird das Spielersegment durch folgenden Funktionsaufruf zur Entfernung markiert:

    removeSharedMemory(&game->playerSegmentId);

4.5 Die Shared-Memory-ID des Spielersegments wird nach erfolgreicher Markierung auf -1 gesetzt.

4.6 Bei Programmbeendigung werden alle verbliebenen gültigen Shared-Memory-IDs im Hauptsegment überprüft und zur Entfernung markiert.

4.7 Nicht mehr benötigte Sockets und Pipe-Enden werden geschlossen.

4.8 Der Connector-Prozess wird gegebenenfalls terminiert und mithilfe von waitpid() abgeholt.

4.9 Die lokalen Shared-Memory-Anbindungen werden aufgehoben.

Die Zugriffe auf gemeinsam verwendete Ressourcen müssen zwischen Thinker und Connector abgestimmt werden.

Die vollständige Integration der Ressourcenfreigabe in sämtliche Exit-Pfade des Reversi-Clients, insbesondere bei Ctrl-C, erfolgt in Abstimmung mit den übrigen Gruppenmitgliedern.


5. Regelwerk

Das Spielfeld wird durch ein zweidimensionales Array board[row][col] mit variabler Zeilen- und Spaltenanzahl repräsentiert.

B = Schwarzer Spielstein
W = Weißer Spielstein
* = Unbesetztes Spielfeld

Ein Spielzug ist gültig, wenn sich das Zielfeld innerhalb der Spielfeldgrenzen befindet, das Zielfeld unbesetzt ist und mindestens ein gegnerischer Spielstein in einer der acht Richtungen durch einen eigenen Spielstein eingeschlossen wird.

5.1 isInsideBoard()

Überprüft, ob sich die angegebenen Koordinaten innerhalb der Spielfeldgrenzen befinden.

5.2 getOpponent()

Bestimmt die gegnerische Spielfarbe.

5.3 countFlips()

Bestimmt die Anzahl der eingeschlossenen gegnerischen Spielsteine entlang einer vorgegebenen Richtung.

Die Funktion zählt aufeinanderfolgende gegnerische Spielsteine mithilfe einer while-Schleife.

Wird die Reihe durch einen eigenen Spielstein abgeschlossen, wird die Anzahl der eingeschlossenen Spielsteine zurückgegeben.

Andernfalls wird 0 zurückgegeben.

5.4 isValidMove()

Überprüft, ob ein Spielzug entsprechend den Reversi-Regeln gültig ist.


6. Mathematische Darstellung der Richtungsvektoren

Die acht Richtungsvektoren werden entsprechend dem kartesischen Koordinatensystem definiert.

Norden:       ( 0,  1)
Nordosten:    ( 1,  1)
Osten:        ( 1,  0)
Südosten:     ( 1, -1)
Süden:        ( 0, -1)
Südwesten:    (-1, -1)
Westen:       (-1,  0)
Nordwesten:   (-1,  1)

Die x-Achse wächst nach rechts und die y-Achse nach oben.

Da der Zeilenindex eines zweidimensionalen C-Arrays nach unten wächst, muss die y-Komponente bei der Berechnung des Zeilenindex entsprechend berücksichtigt werden.

Für einen Schritt k gilt:

    int r = row - k * dy;
    int c = col + k * dx;

Dadurch können sämtliche acht Richtungen mithilfe eines einheitlichen Algorithmus untersucht werden.


7. Umdrehen der Spielsteine

Die Funktion applyMove() führt einen gültigen Reversi-Spielzug aus.

Zunächst wird mithilfe von isValidMove() überprüft, ob der Spielzug gültig ist.

Bei einem ungültigen Spielzug wird false zurückgegeben. Das Spielfeld bleibt unverändert.

Bei einem gültigen Spielzug werden alle acht Richtungen untersucht.

Mithilfe von countFlips() wird die Anzahl der eingeschlossenen gegnerischen Spielsteine bestimmt. Anschließend werden diese Spielsteine in die eigene Spielfarbe umgewandelt.

Nach Abschluss der Richtungsprüfung wird der eigene Spielstein auf das Zielfeld gesetzt und true zurückgegeben.

Das Zielfeld wird bewusst erst nach der Richtungsprüfung belegt, da countFlips() ein unbesetztes Zielfeld voraussetzt.

Für spätere Simulationen der Spielintelligenz sollte die Funktion auf einer lokalen Kopie des Spielfeldes angewendet werden.


8. Makefile und Kompilierung

Das Makefile automatisiert die Kompilierung und Ausführung der einzelnen Testprogramme.

Die folgenden Compileroptionen werden verwendet:

-std=c17
Verwendung des C17-Sprachstandards.

-Wall
Aktivierung allgemeiner Compilerwarnungen.

-Wextra
Aktivierung zusätzlicher Compilerwarnungen.

-Werror
Behandlung von Compilerwarnungen als Fehler.

-g
Erzeugung von Debugging-Informationen.

-MMD
Automatische Erzeugung von Header-Abhängigkeiten.

-MP
Erzeugung zusätzlicher leerer Regeln für Headerdateien.

Die automatisch erzeugten Abhängigkeitsdateien werden mithilfe der folgenden Makefile-Anweisung eingebunden:

    -include $(DEPS)

Dadurch werden Änderungen an Headerdateien bei der erneuten Kompilierung automatisch berücksichtigt.


9. Verfügbare Makefile-Befehle

make
Kompiliert alle drei Testprogramme.

make all
Kompiliert alle drei Testprogramme.

make rules
Kompiliert das Regelwerk-Testprogramm.

make flips
Kompiliert das Umdrehen-Testprogramm.

make test_cleanUp
Kompiliert das CleanUp-Testprogramm.

make test-rules
Führt die Tests des Regelwerks aus.

make test-flips
Führt die Tests des Umdrehens aus.

make test-cleanup
Führt die Tests der Ressourcenfreigabe aus.

make test
Führt sämtliche Unit-Tests aus.

make valgrind
Führt die Speicher- und Ressourcenprüfung für alle drei Testprogramme durch.

make clean
Entfernt erzeugte Programme, Objektdateien und Abhängigkeitsdateien.

make rebuild
Entfernt sämtliche durch das Makefile erzeugten Dateien und kompiliert anschließend alle Programme erneut.

make help
Zeigt alle verfügbaren Makefile-Befehle an.


10. Manuelle Kompilierung

10.1 Regelwerk

    gcc -std=c17 -Wall -Wextra -Werror -g rules.c flips.c test_rules.c -o rules

    ./rules

10.2 Umdrehen

    gcc -std=c17 -Wall -Wextra -Werror -g rules.c flips.c test_flips.c -o flips

    ./flips

10.3 CleanUp

    gcc -std=c17 -Wall -Wextra -Werror -g cleanUp.c test_cleanUp.c -o test_cleanUp

    ./test_cleanUp

Die Testprogramme werden separat kompiliert, da jede Testdatei eine eigene main()-Funktion enthält.


11. Unit-Tests

11.1 Regelwerk

Überprüfung der Spielfeldgrenzen.
Überprüfung bereits belegter Spielfelder.
Überprüfung gültiger und ungültiger Spielzüge.
Überprüfung fehlender gegnerischer Spielsteine.
Überprüfung des unveränderten Spielfeldes bei ungültigen Spielzügen.

11.2 Umdrehen

Überprüfung einzelner gegnerischer Spielsteine.
Überprüfung mehrerer gegnerischer Spielsteine.
Überprüfung aller acht Richtungen.
Überprüfung beider Spielfarben.
Überprüfung ungültiger Spielzüge.
Überprüfung der Spielfeldgrenzen.

11.3 CleanUp

Überprüfung der Shared-Memory-Anbindung.
Überprüfung der Shared-Memory-Freigabe.
Überprüfung des normalen Prozessabschlusses.


12. Speicher- und Ressourcenprüfung mit Valgrind

Die Speicherprüfung erfolgt mithilfe von Valgrind.

Folgende Optionen werden verwendet:

--leak-check=full
Detaillierte Überprüfung auf Speicherlecks.

--show-leak-kinds=all
Anzeige sämtlicher Arten von Speicherlecks.

--track-origins=yes
Ermittlung der Herkunft nicht initialisierter Werte.

--trace-children=yes
Überprüfung nachfolgender Kindprogramme.

--track-fds=yes
Überprüfung offener Filedeskriptoren.

--error-exitcode=1
Rückgabe eines Fehlerstatus bei erkannten Valgrind-Fehlern.

Die Speicherprüfung wird für folgende Programme durchgeführt:

    ./rules
    ./flips
    ./test_cleanUp

Alle drei Prüfungen können gemeinsam ausgeführt werden:

    make valgrind


13. Überprüfung der Shared-Memory-Segmente

Zur Überprüfung verbliebener System-V-Shared-Memory-Segmente wird folgender Befehl verwendet:

    ipcs -m

Die vorhandenen Shared-Memory-Segmente werden vor und nach der Testausführung verglichen.

    ipcs -m
    make test
    make valgrind
    ipcs -m

Nach erfolgreicher Ressourcenfreigabe sollten keine zusätzlichen, durch die Testprogramme erzeugten Shared-Memory-Segmente zurückbleiben.

Valgrind ersetzt diese separate Shared-Memory-Prüfung nicht.


14. Betriebssystemabhängigkeit

Die Implementierung verwendet POSIX-Funktionen und System-V-Shared-Memory.

Die abschließenden Systemtests sollten unter Linux beziehungsweise WSL durchgeführt werden.

14.1 Installation von Valgrind unter Ubuntu oder WSL

    sudo apt update
    sudo apt install valgrind
    valgrind --version

14.2 Verwendung unter macOS

Die Kompilierung und Ausführung der Unit-Tests kann grundsätzlich auch unter macOS erfolgen.

Die Verfügbarkeit von Valgrind hängt von der verwendeten macOS-Version und der Prozessorarchitektur ab.

Diese können mit folgenden Befehlen überprüft werden:

    uname -m
    sw_vers

Eine inoffizielle macOS-Portierung von Valgrind befindet sich unter:

https://github.com/LouisBrunner/valgrind-macos

Vor der Installation muss die Kompatibilität mit dem verwendeten Betriebssystem überprüft werden.

Falls Valgrind nicht verfügbar ist, können die Unit-Tests weiterhin mithilfe von make test ausgeführt werden.

Die Fehlermeldung "make: valgrind: No such file or directory" bedeutet, dass Valgrind nicht gefunden wurde. Sie stellt keinen Fehler der CleanUp-Implementierung dar.


15. Aktueller Entwicklungsstand

Die Funktionsnamen zwischen cleanUp.c und cleanUp.h wurden vereinheitlicht.

Die gemeldeten Compilerfehler bezüglich errno, shutdownRequested, des Zuweisungsoperators und der unbeabsichtigten Endlosrekursion wurden korrigiert.

Das Makefile wurde um die Ziele clean, rebuild und help erweitert.

Die automatische Verwaltung der Header-Abhängigkeiten wurde ergänzt.

Die Valgrind-Prüfung wurde auf sämtliche drei Testprogramme erweitert.

Alle sieben bisherigen Flip-Tests wurden bestanden.

Die bisherigen Regelwerk-Tests 1 bis 7 wurden bestanden. Die abschließende Wiederholung nach Korrektur des letzten Testfalls steht noch aus.

Die abschließende Kompilierung und Testausführung der aktualisierten CleanUp-Implementierung sowie die vollständige Speicher- und Ressourcenprüfung müssen noch bestätigt werden.

Die vollständige Integration der CleanUp-Funktionen in sämtliche Exit-Pfade des Reversi-Clients steht noch aus.


16. Weiterentwicklung

Das Regelwerk und die Implementierung zum Umdrehen der Spielsteine bilden eine Grundlage für die spätere Spielzugberechnung des Thinkers.

Die Integration der Ressourcenfreigabe, der Prozesskommunikation und der Spielintelligenz erfolgt in Abstimmung mit den übrigen Gruppenmitgliedern und entsprechend den Anforderungen der folgenden Meilensteine.
