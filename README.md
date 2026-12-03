# MS01 – Teil A: TCP-Verbindungsaufbau

## 1. Zielsetzung

Dieser Teil des Systempraktikums implementiert den TCP-Verbindungsaufbau zwischen dem Reversi-Client und dem Gameserver der LMU München.

Die Implementierung stellt einen gültigen Socket-File-Descriptor bereit, der anschließend für die Protokollkommunikation in `performConnection()` verwendet werden kann.

## 2. Implementierte Funktionalitäten

- Auflösung des Hostnamens mittels `getaddrinfo()`
- Erzeugung eines TCP-Sockets mittels `socket()`
- Verbindungsaufbau mittels `connect()`
- Unterstützung von IPv4 und IPv6
- Iteration über verfügbare Netzwerkadressen
- Fehlerbehandlung bei fehlgeschlagenen Systemaufrufen
- Freigabe reservierter Adressinformationen mittels `freeaddrinfo()`
- Schließen nicht erfolgreich verbundener Sockets mittels `close()`
- Unterstützung alternativer Serverparameter für den Mock-Server
- Verwendung des gemeinsamen Headers `sysprakClient.h`
- Untersuchung und Dokumentation des Gameserver-Protokolls

## 3. Dateistruktur

| Datei | Beschreibung |
|---|---|
| `connection.c` | Implementierung des TCP-Verbindungsaufbaus |
| `sysprakClient.h` | Gemeinsamer Header für Konstanten, Typdefinitionen, Makros und Funktionsprototypen |
| `test_connection.c` | Eigenständiges Testprogramm für den Verbindungsaufbau |
| `Makefile` | Automatisierung der Kompilierung und des Linkens |
| `README.md` | Dokumentation des Netzwerkmoduls |

Die bisherigen Headerdateien `connection.h` und `constants.h` wurden in den gemeinsamen Header `sysprakClient.h` integriert und werden nicht mehr benötigt.

Die benötigten Systemheader werden grundsätzlich direkt in den jeweiligen C-Dateien eingebunden. Abhängigkeiten, die für Deklarationen im gemeinsamen Header erforderlich sind, bleiben dort erhalten.

Das Feature-Test-Makro `_POSIX_C_SOURCE` bleibt am Anfang von `connection.c` erhalten.

## 4. Funktionsschnittstelle

```c
int connectToGameserver(void);
```

### Rückgabewerte

- `>= 0`: Gültiger Socket-File-Descriptor bei erfolgreichem Verbindungsaufbau.
- `-1`: Verbindungsaufbau fehlgeschlagen.

Der erfolgreich verbundene Socket wird an den Aufrufer zurückgegeben. Dieser ist für das anschließende Schließen des Sockets verantwortlich.

Die Funktionsdeklaration befindet sich in `sysprakClient.h`.

## 5. Serverkonfiguration

Die Standardkonfiguration befindet sich im gemeinsamen Header `sysprakClient.h`.

```c
#define GAMEKINDNAME "Reversi"

#ifndef PORTNUMBER
#define PORTNUMBER 1357
#endif

#ifndef HOSTNAME
#define HOSTNAME "sysprak.priv.lab.nm.ifi.lmu.de"
#endif
```

### Standardparameter

| Parameter | Wert |
|---|---|
| GAMEKINDNAME | Reversi |
| HOSTNAME | sysprak.priv.lab.nm.ifi.lmu.de |
| PORTNUMBER | 1357 |
| Transportprotokoll | TCP |
| Getestete Gameserver-Version | 2.3 |
| Akzeptierte Client-Version | 2.0 |

Durch die bedingten Präprozessordirektiven `#ifndef` und `#endif` können `HOSTNAME` und `PORTNUMBER` beim Kompilieren überschrieben werden, ohne den Quellcode verändern zu müssen.

## 6. Mock-Server-Kompatibilität

Zur Unterstützung automatisierter Tests kann das Netzwerkmodul für einen lokalen Mock-Server kompiliert werden.

| Parameter | LMU-Gameserver | Mock-Server |
|---|---|---|
| HOSTNAME | sysprak.priv.lab.nm.ifi.lmu.de | 127.0.0.1 |
| PORTNUMBER | 1357 | 13570 |

Die Überschreibung erfolgt über die Compileroption `-D`.

```bash
-DHOSTNAME='"127.0.0.1"' -DPORTNUMBER=13570
```

Dadurch kann dieselbe Netzwerkimplementierung sowohl für den regulären Gameserver als auch für den lokalen Mock-Server verwendet werden.

## 7. Kompilierung und Ausführung

### Voraussetzungen

- GCC oder Clang
- POSIX-kompatible Entwicklungsumgebung
- Netzwerkzugang zum LMU-Gameserver für reale Verbindungstests
- Gegebenenfalls eine aktive VPN-Verbindung zum Münchner Wissenschaftsnetz (MWN)

### Standardkonfiguration

Das Netzwerkmodul kann unabhängig vom vollständigen Gruppenprogramm kompiliert und getestet werden, sofern `test_connection.c` eine eigene `main()`-Funktion enthält.

```bash
gcc -std=gnu11 -Wall -Wextra -Werror -g \
    connection.c test_connection.c \
    -o test_connection
```

Ausführung:

```bash
./test_connection
```

### Mock-Server-Konfiguration

```bash
gcc -std=gnu11 -Wall -Wextra -Werror -g \
    -DHOSTNAME='"127.0.0.1"' \
    -DPORTNUMBER=13570 \
    connection.c test_connection.c \
    -o test_connection_mock
```

Ausführung bei laufendem Mock-Server:

```bash
./test_connection_mock
```

Das eigenständige Testprogramm dient ausschließlich der Überprüfung des TCP-Verbindungsaufbaus und nicht der vollständigen Prolog-Kommunikation.

## 8. Fehlerbehandlung

Folgende Fehlerfälle werden berücksichtigt:

- Hostname kann nicht aufgelöst werden.
- Socket kann nicht erzeugt werden.
- Gameserver ist nicht erreichbar.
- Verbindungsaufbau wird verweigert.
- Keine der verfügbaren Netzwerkadressen ermöglicht einen erfolgreichen Verbindungsaufbau.

Die Fehlermeldungen werden mittels `perror()`, `fprintf()` und `gai_strerror()` ausgegeben.

Nicht erfolgreich verbundene Sockets werden geschlossen. Die durch `getaddrinfo()` reservierten Adressinformationen werden mittels `freeaddrinfo()` freigegeben.

## 9. Untersuchung des Gameserver-Protokolls

Das Gameserver-Protokoll wurde zusätzlich durch manuelle Verbindungstests mittels Netcat (`nc`) untersucht.

### 9.1 Verbindungsaufbau

```bash
nc sysprak.priv.lab.nm.ifi.lmu.de 1357
```

Der Gameserver meldete sich mit:

```text
+ MNM Gameserver v2.3 accepting connections
```

Die Client-Version `2.0` wurde erfolgreich akzeptiert.

### 9.2 Zuordnung der Spielernummern

Durch zwei separate Testpartien wurde festgestellt, dass der Gameserver eine nullbasierte Spielernummerierung verwendet.

Sowohl `PLAYER 0` als auch `PLAYER 1` wurden vom Gameserver erfolgreich akzeptiert.

Für die Kommandozeilenparameter des Clients ergibt sich folgende vorgesehene Zuordnung:

| Kommandozeilenparameter | Gameserver-Kommando | Server-Spielernummer |
|---|---|---|
| `-p 1` | `PLAYER 0` | 0 |
| `-p 2` | `PLAYER 1` | 1 |

Die Umrechnung kann grundsätzlich durch Subtraktion von 1 erfolgen, sofern eine gültige Spielernummer ausdrücklich angefordert wurde.

Die tatsächliche Umsetzung dieser Zuordnung im vollständigen Client muss noch getestet werden.

### 9.3 Zuordnung der Spielfarben

Bei den untersuchten Standardeinstellungen ergaben sich folgende Hinweise auf die Farbzuordnung:

| Spielernummer | Erwartete Spielfarbe | Protokollzeichen |
|---|---|---|
| 0 | Schwarz | B |
| 1 | Weiß | W |

Spieler 0 erhielt in der beobachteten Startposition den ersten Spielzug.

Die Farbzuordnung wird zusätzlich durch die Spielernamen der zweiten Testpartie gestützt. Eine abschließende Bestätigung durch einen tatsächlich ausgeführten Spielzug steht noch aus.

### 9.4 Koordinatensystem des Spielfeldes

Für das getestete 8x8-Spielfeld gilt:

- Spalten: A bis H, von links nach rechts.
- Zeilen: 1 bis 8, von unten nach oben.
- Übertragungsreihenfolge der Zeilen: 8 bis 1.
- Übertragungsreihenfolge der Spalten: von links nach rechts.

```text
    A B C D E F G H
  +-----------------+
8 | * * * * * * * * |
7 | * * * * * * * * |
6 | * * * * * * * * |
5 | * * * * * * * * |
4 | * * * * * * * * |
3 | * * * * * * * * |
2 | * * * * * * * * |
1 | * * * * * * * * |
  +-----------------+
```

Die Darstellung dient ausschließlich der Veranschaulichung des Koordinatensystems und entspricht keinem tatsächlichen Spielstand.

| Position | Koordinate |
|---|---|
| Obere linke Ecke | A8 |
| Obere rechte Ecke | H8 |
| Untere linke Ecke | A1 |
| Untere rechte Ecke | H1 |

### 9.5 Darstellung der Spielfelder

| Zeichen | Bedeutung |
|---|---|
| `B` | Schwarzer Spielstein |
| `W` | Weißer Spielstein |
| `*` | Unbesetztes Feld |

Die Größe des Spielfeldes wird durch das FIELD-Kommando übertragen.

Beispiel:

```text
+ FIELD 8,8
```

Dabei bezeichnet der erste Wert die Anzahl der Spalten und der zweite Wert die Anzahl der Zeilen.

Die Implementierung sollte die übermittelten Dimensionen berücksichtigen und nicht grundsätzlich von einem 8x8-Spielfeld ausgehen.

### 9.6 Zeitkritische Protokollkommunikation

Auf folgende Serverkommandos muss der Client rechtzeitig reagieren:

| Serverkommando | Erwartete Clientreaktion |
|---|---|
| `WAIT` | `OKWAIT` |
| `ENDFIELD` innerhalb einer MOVE-Sequenz | `THINKING` |
| `OKTHINK` | Übermittlung eines gültigen Spielzugs mittels `PLAY` innerhalb der erlaubten Zugzeit |

Die maximal verfügbare Zugzeit wird in Millisekunden angegeben.

Beim durchgeführten Servertest wurde folgende Nachricht empfangen:

```text
+ MOVE 3000
```

Dies entspricht einer maximalen Zugzeit von 3000 Millisekunden.

Bei Überschreitung der erlaubten Antwortzeit beendet der Gameserver die Verbindung mit einer entsprechenden TIMEOUT-Fehlermeldung.

Die Ergebnisse der Protokolluntersuchung wurden zusätzlich als Kommentar in `sysprakClient.h` dokumentiert.

## 10. Integration in das Gesamtprojekt

Das Netzwerkmodul stellt die Grundlage für die weitere Implementierung des Connectors bereit.

Vorgesehener Programmablauf:

```text
main()
    |
    v
connectToGameserver()
    |
    +-- getaddrinfo()
    +-- socket()
    +-- connect()
    +-- freeaddrinfo()
    |
    v
Socket-File-Descriptor
    |
    v
performConnection()
    |
    v
close()
```

Die Implementierung der Hauptfunktion, der Kommandozeilenparameter und der vollständigen Protokollverarbeitung erfolgt in den weiteren Modulen des Gruppenprojekts.

Die Implementierung der Hauptfunktion `main()` ist nicht Bestandteil von Teil A.

## 11. Teststatus

### TCP-Verbindungsaufbau

- [x] Erfolgreiche Kompilierung von `connection.c` ohne Warnungen
- [x] Erreichbarkeit des LMU-Gameservers mittels Netcat überprüft
- [ ] Eigenständiges C-Testprogramm abschließend getestet
- [ ] Verbindung zum lokalen Mock-Server überprüft
- [ ] Fehlerbehandlung bei nicht laufendem Gameserver getestet
- [ ] Integration mit `performConnection()`
- [ ] Automatisierte Mock-Server-Tests

### Header-Umstellung

- [x] Gemeinsamer Header `sysprakClient.h` eingebunden
- [x] `connection.c` auf den gemeinsamen Header umgestellt
- [x] `test_connection.c` auf den gemeinsamen Header umgestellt
- [x] `_POSIX_C_SOURCE` beibehalten
- [x] README an die neue Headerstruktur angepasst
- [ ] Entfernung sämtlicher veralteter Headerreferenzen abschließend überprüft

### Gameserver-Protokoll

- [x] Gameserver-Version 2.3 festgestellt
- [x] Client-Version 2.0 erfolgreich getestet
- [x] Game-ID erfolgreich übermittelt
- [x] `PLAYER 0` erfolgreich getestet
- [x] `PLAYER 1` erfolgreich getestet
- [x] Übertragung des Spielfeldes überprüft
- [x] Koordinatensystem des Spielfeldes überprüft
- [x] Bedeutung der Spielfeldzeichen dokumentiert
- [x] Protokollinformationen in `sysprakClient.h` dokumentiert
- [ ] Farbzuordnung durch einen tatsächlichen Spielzug abschließend bestätigt
- [ ] Kommandozeilenparameter-Zuordnung im vollständigen Client getestet

## 12. Projektinformationen

- Veranstaltung: Systempraktikum
- Universität: Ludwig-Maximilians-Universität München
- Semester: WiSe 2026/27
- Gruppe: 03
- Projekt: Reversi-Client
- Meilenstein: MS01
- Aufgabenbereich: Teil A – TCP-Verbindungsaufbau und Protokolluntersuchung
- Programmiersprache: C
- Repository: LRZ-GitLab
- Branch: `MS-01`
