# MS01 - Protokoll

23.11.26 - in Bearbeitung
Meilenstein in Main gemerged am:

## 1. Aufgabenverteilung

Aufgabe:                Bearbeitet von:     offen/erledigt am:
- connect               Gabriel             erledigt 28.11.26
- Serverprotokoll       Gabriel             erledigt 03.12.26
- README                Gabriel             erledigt 03.12.26
- Kommandozeile         Daniela             erledigt 27.11.26
- Makefile              Daniela             erledigt 27.11.26
- Mockserver            Daniela             erledigt 27.11.26
- gemeinsamer Header    Daniela             erledigt 03.12.26
- Zeilenpuffer          Lukas               erledigt 03.12.26
- Debug-Log             Lukas               erledigt 03.12.26
- performConnection     Jonas               erledigt 04.12.26
- main.c                Jonas               erledigt 04.12.26
- Integrations- und Systemtests Jonas       Mock-Tests erledigt 04.12.26, echter Gameserver erledigt


## 2. Durchgeführte Tests
- Zeilenpuffer (make test, 6 Prüfungen): normale Zeile, mehrere Zeilen hintereinander, Nachricht in zwei Teilen, zu lange Zeile, Verbindungsende
- Kommandozeile (make test, 20 Prüfungen): gültige und ungültige Aufrufe mit -g und -p
- Prolog mit Mockserver (make mocktest, 22 Fälle, alle erfolgreich): erfolgreicher Prolog, Spielerwahl mit -p, Zeilen in Stücken, Fehlermeldungen des Servers, ungültige Serverzeilen, Verbindungsabbruch, Server nicht erreichbar
- Makefile: alle Ziele (make, dev, test, mock, mocktest, clean)
- Gameserver manuell mit netcat: Verbindung, Clientversion, Game-ID, PLAYER 0 und PLAYER 1, Spielerliste, Spielfeld, Timeout
- Integrationstests am echten MNM-Gameserver v2.3 (6 Fälle, alle erfolgreich): existierendes Spiel, falsche Game-ID, besetztes Spiel,
  Spielerwahl mit -p 1 und -p 2, zwei gleichzeitig verbundene eigene Clients mittels GDB
- Unbekannter Host: separate Kompilierung mit -DHOSTNAME und nicht existierendem Hostnamen; korrekte Fehlerbehandlung und Exit-Code 1
- Valgrind (4 Fälle, alle erfolgreich): erfolgreicher Prolog, falsche Game-ID, besetztes Spiel, unbekannter Host; keine Speicherfehler,
  Speicherlecks oder unbeabsichtigt offenen Sockets festgestellt

## 3. Probleme
- Anfangs hatte jedes Modul eigene Headerdateien, am 03.12.26 in sysprakClient.h zusammengeführt
- Zeilenpuffer erkannte das Zeilenende nicht und schloss die Zeile nicht ab, am 03.12.26 behoben
- PLAYER-Nummer bei -p war anfangs unklar, geklärt (-p 1 -> PLAYER 0, -p 2 -> PLAYER 1) und am 04.12.26 umgesetzt
- Ohne main.c ließ sich der Client nicht bauen und komplett testen, mit main.c am 04.12.26 gelöst
- Prolog behandelte ein Verbindungsende des Servers nicht als Fehler, am 04.12.26 behoben
- Zeilenpuffer-Test prüfte die Ergebnisse nicht, am 04.12.26 behoben
- Debug-Log gab den Zeitstempel nicht aus, am 04.12.26 behoben
- Fehlertexte des Servers noch nicht mit dem echten Gameserver abgeglichen

## 4. Fazit
Alle zugeteilten Aufgaben wurden im Zeitraum der Meilensteinplanung implementiert. Anpassungen und Tests wurden bis zum darauffolgenden Freitag, 07.12.26 erledigt.
