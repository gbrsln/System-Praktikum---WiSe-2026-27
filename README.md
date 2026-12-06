# Systempraktikum – Reversi-Client

**Ludwig-Maximilians-Universität München (LMU)**  
Wintersemester 2026/27  
Gruppe 03 – Meilenstein 01 (MS01)

---

## 1. Projektbeschreibung

Im Rahmen des Systempraktikums entwickeln wir einen netzwerkfähigen Client für das Brettspiel Reversi in der Programmiersprache C.

Der Client kommuniziert über eine TCP-Verbindung mit dem MNM-Gameserver der LMU München. Der Gameserver verwaltet den Spielverlauf und überprüft die Einhaltung der Spielregeln, während der Client für die Kommunikation mit dem Server und in späteren Meilensteinen für die Berechnung gültiger Spielzüge verantwortlich ist.

Die Entwicklung erfolgt schrittweise über mehrere Meilensteine.

Der Schwerpunkt von MS01 liegt auf dem Aufbau der Netzwerkverbindung, der Verarbeitung der Kommandozeilenargumente sowie der Implementierung der ersten Protokollphase, des sogenannten Prologs.

---

## 2. Ziele des Meilensteins MS01

Die wesentlichen Aufgaben dieses Meilensteins sind:

- Verarbeitung der Kommandozeilenargumente.
- Validierung der Game-ID und der gewünschten Spielernummer.
- Aufbau einer TCP-Verbindung zum Gameserver.
- Namensauflösung mittels `getaddrinfo()`.
- Implementierung der Prolog-Phase.
- Zeilenorientierte Kommunikation mit dem Gameserver.
- Verarbeitung positiver und negativer Serverantworten.
- Formatierte Ausgabe der empfangenen Spielinformationen.
- Einheitliche Fehlerbehandlung.
- Einführung einer gemeinsamen Headerdatei.
- Automatisierung der Kompilierung mittels Makefile.
- Durchführung von Unit-Tests, Mock-Tests und realen Servertests.
- Dokumentation der für die weiteren Meilensteine relevanten Protokolleigenschaften.

---

## 3. Projektstruktur

```text
Reversi/
└── MS01/
    ├── tests/
    ├── .gitignore
    ├── Makefile
    ├── README.md
    ├── args.c
    ├── connection.c
    ├── performConnection.c
    ├── Zeilenpuffer.c
    ├── sysprakClient.h
    └── test_connection.c
```

### 3.1 Beschreibung der einzelnen Dateien

| Datei | Verantwortungsbereich |
|---|---|
| `args.c` | Verarbeitung und Validierung der Kommandozeilenargumente |
| `connection.c` | Aufbau der TCP-Verbindung zum Gameserver |
| `performConnection.c` | Implementierung der Prolog-Kommunikation |
| `Zeilenpuffer.c` | Zeilenorientiertes Empfangen von Servernachrichten |
| `sysprakClient.h` | Gemeinsame Konstanten, Datentypen, Funktionsprototypen und Debug-Makros |
| `test_connection.c` | Separater Test der Netzwerkverbindung |
| `Makefile` | Automatisierte Kompilierung, Verlinkung und Testausführung |
| `.gitignore` | Ausschluss nicht benötigter lokaler und generierter Dateien |
| `tests/` | Unit-Tests und Mock-Server-Tests |
| `README.md` | Technische Dokumentation des gesamten Meilensteins |

Der Einstiegspunkt des vollständigen Clients (`main()`) dient der späteren Zusammenführung der einzelnen Module.

---

## 4. Softwarearchitektur

Der Client ist modular aufgebaut. Die einzelnen Aufgabenbereiche werden in separate C-Dateien ausgelagert, um die Wartbarkeit, Testbarkeit und Erweiterbarkeit des Programms zu verbessern.

Der vorgesehene Programmablauf lautet:

```text
Kommandozeilenargumente
          |
          v
       main()
          |
          v
       args.c
          |
          v
    connection.c
          |
          v
 performConnection.c
          |
          v
   Zeilenpuffer.c
          |
          v
    MNM-Gameserver
```

Alle Module greifen auf die gemeinsamen Deklarationen in `sysprakClient.h` zurück.

Die eigentliche Spielintelligenz sowie die Aufteilung in Thinker- und Connector-Prozesse sind nicht Bestandteil der primären Implementierungsziele von MS01.

---

## 5. Gemeinsame Headerdatei

### 5.1 Vereinheitlichung der Headerstruktur

Zur Verbesserung der Übersichtlichkeit und zur Vermeidung redundanter Deklarationen wurde eine gemeinsame Headerdatei eingeführt:

```c
#include "sysprakClient.h"
```

Die bisher getrennten projektspezifischen Header wurden in dieser Datei zusammengeführt. Die nicht mehr benötigten Headerdateien wurden aus dem Projekt entfernt.

Die gemeinsame Headerdatei enthält insbesondere:

- Projektspezifische Konstanten.
- Gemeinsame Datentypen und Strukturen.
- Funktionsprototypen.
- Debug-Makros.
- Dokumentation des Gameserver-Protokolls.

### 5.2 Include-Strategie

Jede C-Datei bindet die von ihr benötigten Systemheader selbst ein.

Beispielsweise verwendet `connection.c` unter anderem:

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <netdb.h>
#include <unistd.h>

#include "sysprakClient.h"
```

Das Feature-Test-Makro `_POSIX_C_SOURCE` bleibt am Anfang der Quelldatei vor den Includes definiert.

Systemheader, die unmittelbar für Deklarationen oder Makros innerhalb des gemeinsamen Headers erforderlich sind, stellen eine technische Abhängigkeit des Headers dar und müssen entsprechend berücksichtigt werden.

Diese Struktur ermöglicht:

- Eine bessere Trennung der Module.
- Nachvollziehbare Abhängigkeiten.
- Vermeidung redundanter Deklarationen.
- Einfachere Code-Reviews.
- Bessere Erweiterbarkeit in den kommenden Meilensteinen.

### 5.3 Zentrale Konstanten

| Konstante | Wert |
|---|---|
| `GAMEKINDNAME` | `"Reversi"` |
| `HOSTNAME` | `"sysprak.priv.lab.nm.ifi.lmu.de"` |
| `PORTNUMBER` | `1357` |
| `GAME_ID_LENGTH` | `13` |
| `NO_PLAYER_REQUESTED` | `0` |

Hostname und Portnummer können für Mock-Tests über Compilerdefinitionen überschrieben werden.

### 5.4 Include Guard

Die gemeinsame Headerdatei verwendet einen Include Guard, um mehrfache Einbindungen innerhalb einer Übersetzungseinheit zu verhindern.

```c
#ifndef SYSPRAK_CLIENT_H
#define SYSPRAK_CLIENT_H

/* Gemeinsame Deklarationen */

#endif
```

---

## 6. Verarbeitung der Kommandozeilenargumente

Die Verarbeitung der Kommandozeilenargumente erfolgt in `args.c`.

Der vorgesehene Programmaufruf lautet:

```bash
./sysprak-client -g GAME-ID -p 1
```

Alternativ:

```bash
./sysprak-client -g GAME-ID -p 2
```

### 6.1 Unterstützte Argumente

| Argument | Bedeutung |
|---|---|
| `-g` | 13-stellige Game-ID |
| `-p` | Gewünschte Spielernummer (1 oder 2) |

### 6.2 Datenstruktur

Die ausgelesenen Argumente werden in einer gemeinsamen Struktur gespeichert:

```c
typedef struct {
    char gameId[GAME_ID_LENGTH + 1];
    int requestedPlayerNumber;
} CommandLineArguments;
```

Das zusätzliche Zeichen im Array `gameId` dient der Speicherung des Nullterminators `'\0'`.

### 6.3 Schnittstellen

```c
int parseCommandLineArguments(
    int argc,
    char *argv[],
    CommandLineArguments *arguments
);

void printUsage(const char *programName);
```

Die Argumentverarbeitung überprüft die übergebenen Werte und stellt sie den weiteren Programmmodulen zur Verfügung.

---

## 7. Aufbau der TCP-Verbindung

Die Netzwerkverbindung wird in `connection.c` implementiert.

### 7.1 Schnittstelle

```c
int connectToGameserver(void);
```

Die Funktion liefert bei erfolgreichem Verbindungsaufbau den Socket-Dateideskriptor zurück. Im Fehlerfall wird `-1` zurückgegeben.

### 7.2 Verbindungsablauf

```text
Hostname und Portnummer
          |
          v
     getaddrinfo()
          |
          v
        socket()
          |
          v
       connect()
          |
          v
TCP-Verbindung erfolgreich
```

Die Netzwerkimplementierung verwendet insbesondere folgende Funktionen:

| Funktion | Aufgabe |
|---|---|
| `getaddrinfo()` | Auflösen des Hostnamens und Ermitteln geeigneter Netzwerkadressen |
| `socket()` | Erzeugen eines Kommunikationsendpunkts |
| `connect()` | Aufbau einer TCP-Verbindung |
| `freeaddrinfo()` | Freigeben der ermittelten Adressinformationen |
| `close()` | Schließen eines Socket-Dateideskriptors |
| `gai_strerror()` | Ausgabe von Fehlerbeschreibungen der Namensauflösung |

Durch `AF_UNSPEC` können grundsätzlich sowohl IPv4- als auch IPv6-Adressen berücksichtigt werden.

Für die Kommunikation wird ein TCP-Datenstrom (`SOCK_STREAM`) verwendet.

### 7.3 Serverinformationen

| Eigenschaft | Wert |
|---|---|
| Hostname | `sysprak.priv.lab.nm.ifi.lmu.de` |
| Port | `1357` |
| Transportprotokoll | TCP |
| Spielart | Reversi |
| Beim Test beobachtete Serverversion | 2.3 |

Der Gameserver ist über das Münchner Wissenschaftsnetz beziehungsweise einen entsprechenden VPN-Zugang erreichbar.

---

## 8. Zeilenorientierte Kommunikation

Das Protokoll des MNM-Gameservers ist zeilenorientiert. Jede Protokollnachricht wird durch das Newline-Zeichen `'\n'` abgeschlossen.

Da TCP ein kontinuierlicher Bytestrom ist, entspricht ein einzelner Empfangsvorgang nicht zwangsläufig einer vollständigen Protokollzeile.

Eine Nachricht kann auf mehrere Empfangsvorgänge verteilt sein. Ebenso können mehrere Nachrichten gemeinsam empfangen werden.

Die Aufgabe von `Zeilenpuffer.c` besteht darin, vollständige Protokollzeilen für die weitere Verarbeitung bereitzustellen.

### 8.1 Schnittstelle zum Lesen

```c
int readLine(
    int socket_fd,
    char *buffer,
    size_t size
);
```

### 8.2 Schnittstelle zum Senden

```c
int sendLine(int sockfd, const char *line);
```

Die zeilenorientierte Verarbeitung bildet die Grundlage für die Kommunikation zwischen dem Client und dem Gameserver.

---

## 9. Implementierung des Prologs

Die erste Protokollphase dient dem Beitritt zu einer Reversi-Partie und dem Austausch der grundlegenden Spielinformationen.

### 9.1 Schnittstelle

```c
int performConnection(
    int sockfd,
    const char *gameId
);
```

### 9.2 Protokollablauf

`S` bezeichnet den Gameserver, `C` den Client.

```text
S: + MNM Gameserver v2.3 accepting connections

C: VERSION 2.0

S: + Client version accepted -
     please send Game-ID to join

C: ID <GAME-ID>

S: + PLAYING Reversi
S: + <Spielname>

C: PLAYER

S: + YOU <Spielernummer> <Spielername>
S: + TOTAL <Spieleranzahl>
S: + <Gegnernummer> <Gegnername> <Bereitschaft>
S: + ENDPLAYERS
```

Mit `ENDPLAYERS` ist die Prolog-Phase abgeschlossen.

Gemäß der Aufgabenstellung von MS01 kann der Client das Kommando `PLAYER` zunächst ohne zusätzliche Spielernummer übermitteln, sodass ihm ein freier Computerspieler zugewiesen wird.

Die explizite Anforderung bestimmter Spielernummern wurde zusätzlich durch manuelle Servertests untersucht.

### 9.3 Versionskompatibilität

Die Hauptversionsnummer des Clients muss mit der Hauptversionsnummer des Gameservers übereinstimmen.

Beispiel:

| Serverversion | Clientversion | Kompatibel |
|---|---|---|
| v2.3 | 2.0 | Ja |
| v2.3 | 2.3 | Ja |
| v2.3 | 3.0 | Nein |

Die Clientversion wird ohne das Präfix `v` übermittelt.

### 9.4 Positive und negative Antworten

Der Gameserver unterscheidet zwischen positiven und negativen Protokollnachrichten.

| Präfix | Bedeutung |
|---|---|
| `+` | Positive Serverantwort |
| `-` | Negative Serverantwort beziehungsweise Fehlermeldung |

Bei einer negativen Antwort muss der Client den Fehler entsprechend behandeln. Der Server beendet anschließend die Verbindung.

---

## 10. Untersuchung des Gameserver-Protokolls

Zusätzlich zur Implementierung des Prologs wurden praktische Untersuchungen am realen Gameserver durchgeführt.

Diese Ergebnisse dienen insbesondere der Vorbereitung der späteren Meilensteine.

### 10.1 Zuordnung der Spielernummern

Die Kommandozeilenparameter verwenden eine einsbasierte Nummerierung, während der Gameserver eine nullbasierte Nummerierung verwendet.

| Kommandozeilenparameter | Vorgesehener Protokollbefehl |
|---|---|
| `-p 1` | `PLAYER 0` |
| `-p 2` | `PLAYER 1` |

Beide Protokollbefehle wurden erfolgreich am realen Gameserver getestet.

Erster Test:

```text
+ YOU 0 AI
+ TOTAL 2
+ 1 Gabriel 0
+ ENDPLAYERS
```

Zweiter Test:

```text
+ YOU 1 "White" player
+ TOTAL 2
+ 0 "Black" player 0
+ ENDPLAYERS
```

Die Akzeptanz beider Servernummern ist damit bestätigt. Die vollständige Umsetzung der Parameterzuordnung innerhalb des Clients ist im Integrationstest zu überprüfen.

### 10.2 Zuordnung der Spielfarben

Für die untersuchten Standardeinstellungen ergibt sich folgende Zuordnung:

| Spielernummer | Spielfarbe | Protokollzeichen |
|---|---|---|
| 0 | Schwarz | `B` |
| 1 | Weiß | `W` |

Beim ersten Servertest erhielt Spieler 0 unmittelbar eine MOVE-Nachricht. Beim zweiten Servertest erhielt Spieler 1 zunächst eine WAIT-Nachricht.

Dieses Verhalten stimmt mit dem regulären Reversi-Spielbeginn überein, bei dem der schwarze Spieler den ersten Zug ausführt. Zusätzlich wurden entsprechende Standard-Spielernamen beobachtet.

Ein abschließender Nachweis durch ausgeführte Spielzüge steht noch aus.

### 10.3 Koordinatensystem

Für das getestete 8×8-Spielfeld gilt:

- Die Spalten werden mit A bis H bezeichnet.
- Die Spalten verlaufen von links nach rechts.
- Die Zeilen werden mit 1 bis 8 bezeichnet.
- Die Zeilennummern steigen von unten nach oben.
- Der Server überträgt die Zeilen von 8 bis 1.
- Innerhalb einer Zeile werden die Felder von links nach rechts übertragen.

Die folgende Darstellung entspricht dem beobachteten Startzustand:

```text
     A B C D E F G H
   +-----------------+
 8 | * * * * * * * * |
 7 | * * * * * * * * |
 6 | * * * * * * * * |
 5 | * * * W B * * * |
 4 | * * * B W * * * |
 3 | * * * * * * * * |
 2 | * * * * * * * * |
 1 | * * * * * * * * |
   +-----------------+
     A B C D E F G H
```

### 10.4 Darstellung der Spielfelder

| Zeichen | Bedeutung |
|---|---|
| `B` | Schwarzer Spielstein |
| `W` | Weißer Spielstein |
| `*` | Unbesetztes Spielfeld |

### 10.5 Übertragung des Spielfeldes

Beim realen Servertest wurde folgende Befehlssequenz empfangen:

```text
+ MOVE 3000
+ FIELD 8,8
+ 8 * * * * * * * *
+ 7 * * * * * * * *
+ 6 * * * * * * * *
+ 5 * * * W B * * *
+ 4 * * * B W * * *
+ 3 * * * * * * * *
+ 2 * * * * * * * *
+ 1 * * * * * * * *
+ ENDFIELD
```

`FIELD 8,8` bezeichnet die Anzahl der Spalten und Zeilen des Spielfeldes.

`MOVE 3000` gibt eine maximale Zugzeit von 3000 Millisekunden an. Dieser Wert kann vom Gameserver beziehungsweise von der Partie abhängen und darf daher nicht als allgemeine Konstante interpretiert werden.

### 10.6 Timeout-Verhalten

Der Gameserver erwartet innerhalb vorgegebener Zeitgrenzen eine Antwort.

Wird diese Zeitgrenze überschritten, sendet der Server beispielsweise:

```text
- TIMEOUT Be faster next time
```

Anschließend wird die Verbindung beendet.

Die manuellen Tests haben gezeigt, dass eine automatisierte, antwortgesteuerte Protokollverarbeitung erforderlich ist. Sowohl zu spät gesendete Nachrichten als auch eine nicht eingehaltene Kommunikationsreihenfolge können zu Protokollfehlern führen.

### 10.7 Relevante Befehle für spätere Meilensteine

| Servernachricht | Erwartete Clientreaktion |
|---|---|
| `WAIT` | `OKWAIT` |
| `MOVE` | Spielfeld empfangen |
| `ENDFIELD` innerhalb einer MOVE-Sequenz | `THINKING` |
| `OKTHINK` | Berechneten Spielzug mittels `PLAY` übermitteln |
| `MOVEOK` | In die Spielverlaufsphase zurückkehren |
| `GAMEOVER` | Endzustand und Spielergebnisse verarbeiten |
| `QUIT` | Verbindung beenden |

Die vollständige Implementierung dieser Spielverlaufs- und Spielzugphasen ist Gegenstand der späteren Meilensteine.

---

## 11. Fehlerbehandlung

Eine zuverlässige Fehlerbehandlung ist für den Netzwerkclient erforderlich.

Insbesondere müssen folgende Fehlerfälle berücksichtigt werden:

- Ungültige Kommandozeilenargumente.
- Ungültige Game-ID.
- Fehler bei der Namensauflösung.
- Fehler bei der Socket-Erstellung.
- Fehlgeschlagener Verbindungsaufbau.
- Fehler beim Senden oder Empfangen von Nachrichten.
- Nicht unterstützte Serverversion.
- Nicht unterstützte Spielart.
- Nicht verfügbare Spielerplätze.
- Negative Serverantworten.
- Unerwarteter Verbindungsabbruch.
- Überschreitung serverseitiger Zeitgrenzen.

Fehlermeldungen werden entsprechend ihrer Funktion und Ursache auf der Standardfehlerausgabe `stderr` ausgegeben.

Reservierte Ressourcen sollen auch im Fehlerfall ordnungsgemäß freigegeben werden.

---

## 12. Debugging

Für die Unterstützung der Entwicklung wurde ein gemeinsames Debug-Makro eingeführt:

```c
DEBUG_LOG("Verbindung zum Gameserver aufgebaut");
```

Das Debug-Makro ist in `sysprakClient.h` definiert und ermöglicht eine einheitliche Ausgabe von Debug-Informationen.

Die Ausgabe erfolgt über `stderr`, sodass Debug- und reguläre Programmausgaben getrennt verarbeitet werden können.

Der vorhandene Debug-Code enthält außerdem die Ermittlung eines Zeitstempels.

---

## 13. Kompilierung

Die Kompilierung erfolgt über das gemeinsame Makefile.

### 13.1 Voraussetzungen

- C-Compiler, beispielsweise GCC oder Clang.
- Make.
- POSIX-kompatible Entwicklungsumgebung.
- Git.
- Zugang zum Gameserver für reale Verbindungstests.

### 13.2 Standardkompilierung

```bash
make
```

Das Makefile kompiliert die einzelnen Module zu Objektdateien und soll diese anschließend zur ausführbaren Datei `sysprak-client` zusammenführen.

Die Compileroptionen `-Wall` und `-Wextra` dienen der frühzeitigen Erkennung möglicher Programmierfehler.

### 13.3 Entwicklungsmodus

```bash
make dev
```

Im Entwicklungsmodus werden Compilerwarnungen zusätzlich als Fehler behandelt (`-Werror`).

### 13.4 Generierte Dateien entfernen

```bash
make clean
```

Dieser Befehl entfernt die durch das Build-System erzeugten Dateien und Verzeichnisse.

### 13.5 Aktueller Integrationsstand

Die Kompilierung der Module `args.c`, `connection.c`, `performConnection.c` und `Zeilenpuffer.c` wurde erfolgreich beobachtet.

Zum Zeitpunkt der letzten Überprüfung war die Hauptfunktion `main()` noch nicht im vollständigen Client integriert. Daher konnte das Gesamtprogramm noch nicht erfolgreich gelinkt werden.

Dieser Integrationspunkt betrifft die Zusammenführung der einzelnen Module und ist von den separat implementierten und getesteten Funktionen zu unterscheiden.

---

## 14. Teststrategie

Für MS01 werden verschiedene Testebenen verwendet.

### 14.1 Unit-Tests

```bash
make test
```

Die Unit-Tests dienen insbesondere der Überprüfung einzelner Funktionen, beispielsweise der Kommandozeilenverarbeitung.

### 14.2 Mock-Server

```bash
make mock
```

Der Mock-Modus ermöglicht lokale Tests unabhängig vom realen Gameserver.

Der lokale Server kann über das entsprechende Makefile-Target erstellt werden:

```bash
make mockserver
```

### 14.3 Automatisierte Mock-Tests

```bash
make mocktest
```

Mock-Tests ermöglichen die Untersuchung reproduzierbarer Protokollabläufe und verschiedener Fehlerfälle.

Die vorhandenen Makefile-Targets stellen die vorgesehene Testinfrastruktur bereit. Ein vollständig erfolgreicher Durchlauf aller Tests ist nach der Gesamtintegration zu bestätigen.

### 14.4 Separater Verbindungstest

Die Netzwerkverbindung kann unabhängig von der Hauptfunktion des Gesamtprogramms über `test_connection.c` untersucht werden.

Sofern die Testdatei eine eigene Hauptfunktion enthält und keine weiteren Module benötigt, kann sie folgendermaßen kompiliert werden:

```bash
gcc -std=gnu11 -Wall -Wextra -Werror -g \
    connection.c test_connection.c \
    -o test_connection
```

Ausführung:

```bash
./test_connection
```

### 14.5 Reale Servertests und abschließende Integration

Nach der Implementierung und Zusammenführung der einzelnen Module wurde MS01 vollständig abgeschlossen. Die Kommunikation mit dem realen MNM-Gameserver wurde sowohl auf Protokollebene als auch im Rahmen der Integration des gesamten Reversi-Clients untersucht.

#### 14.5.1 Testumgebung

| Eigenschaft | Wert |
|---|---|
| Gameserver | `sysprak.priv.lab.nm.ifi.lmu.de` |
| Portnummer | `1357` |
| Transportprotokoll | TCP |
| Gameserver-Version | 2.3 |
| Client-Protokollversion beim manuellen Test | 2.0 |
| Spielart | Reversi |
| Getestete Spielfeldgröße | 8 × 8 |

#### 14.5.2 Manuelle Protokolltests

Zur Untersuchung des Serverprotokolls wurde zunächst eine direkte TCP-Verbindung mittels Netcat aufgebaut:

```bash
nc sysprak.priv.lab.nm.ifi.lmu.de 1357
```

Im Rahmen dieser Untersuchungen wurden folgende Protokolleigenschaften überprüft:

- Erreichbarkeit des Gameservers.
- Erfolgreicher Aufbau einer TCP-Verbindung.
- Kompatibilität der Client- und Serverversion.
- Akzeptanz einer gültigen 13-stelligen Game-ID.
- Erfolgreiche Anforderung von `PLAYER 0` und `PLAYER 1`.
- Empfang der Spielerinformationen.
- Erfolgreicher Abschluss der Prolog-Phase.
- Empfang eines vollständigen Spielfeldes.
- Zuordnung der Spielfeldkoordinaten.
- Reihenfolge der übertragenen Spielfeldzeilen.
- Verhalten des Gameservers bei Zeitüberschreitungen.
- Einhaltung der vorgeschriebenen Kommunikationsreihenfolge.

Die gewonnenen Erkenntnisse wurden in der gemeinsamen Headerdatei `sysprakClient.h` dokumentiert und stehen sämtlichen Gruppenmitgliedern für die weitere Implementierung zur Verfügung.

#### 14.5.3 Integration des vollständigen Clients

Im abschließenden Integrationsschritt wurden die einzelnen Programmmodule zu einem gemeinsamen Reversi-Client zusammengeführt.

Hierzu gehören insbesondere:

- Verarbeitung der Kommandozeilenargumente.
- Aufbau der TCP-Verbindung.
- Zeilenorientierte Netzwerkkommunikation.
- Verarbeitung der Prolog-Sequenz.
- Gemeinsame Headerstruktur.
- Fehlerbehandlung und Debug-Ausgaben.
- Gemeinsames Build- und Testsystem.
- Zentraler Programmeinstieg über `main()`.

Der vollständige Client kann über das gemeinsame Makefile erstellt werden:

```bash
make clean
make
```

Der vorgesehene Programmaufruf erfolgt anschließend über:

```bash
./sysprak-client -g <GAME-ID> -p 1
```

beziehungsweise:

```bash
./sysprak-client -g <GAME-ID> -p 2
```

#### 14.5.4 Zusammenfassung der Testergebnisse

| Untersuchungsbereich | Ergebnis |
|---|---|
| Erreichbarkeit des Gameservers | Erfolgreich bestätigt |
| TCP-Verbindungsaufbau | Erfolgreich bestätigt |
| Versionskompatibilität | Erfolgreich bestätigt |
| Game-ID | Vom Gameserver akzeptiert |
| PLAYER 0 | Erfolgreich bestätigt |
| PLAYER 1 | Erfolgreich bestätigt |
| Prolog-Sequenz | Erfolgreich am Server untersucht |
| FIELD-Übertragung | Erfolgreich bestätigt |
| Koordinatensystem | Erfolgreich untersucht |
| Timeout-Verhalten | Untersucht und dokumentiert |
| Gemeinsame Headerstruktur | Abgeschlossen |
| Integration der Programmmodule | Abgeschlossen |
| Technische Dokumentation | Abgeschlossen |
| Meilenstein MS01 | Abgeschlossen |




---

## 15. Versionsverwaltung und Zusammenarbeit

Die gemeinsame Entwicklung erfolgt über das LRZ-GitLab-Repository der Gruppe 03.

Der Entwicklungsbranch dieses Meilensteins lautet:

```text
MS-01
```

### 15.1 Aktuellen Stand abrufen

Bei einem als `gitlab` eingerichteten Remote:

```bash
git switch MS-01
git pull --ff-only gitlab MS-01
```

### 15.2 Eigene Änderungen überprüfen

```bash
git status
git diff
```

### 15.3 Änderungen vormerken und committen

```bash
git add <bearbeitete-Dateien>
git commit -m "Beschreibung der Änderungen"
```

Änderungen sollen möglichst thematisch getrennt und mit nachvollziehbaren Commit-Nachrichten dokumentiert werden.

### 15.4 Änderungen hochladen

Entsprechend dem vereinbarten Gruppenworkflow:

```bash
git push gitlab MS-01
```

Vor dem Push müssen gegebenenfalls neuere Änderungen anderer Gruppenmitglieder integriert werden.

### 15.5 Nicht zu versionierende Dateien

Insbesondere folgende lokal erzeugte Dateien sollen grundsätzlich nicht in das gemeinsame Repository aufgenommen werden:

- Objektdateien (`*.o`).
- Kompilierte Programme.
- Debug-Symbole (`*.dSYM`).
- Temporäre Build-Dateien.
- Betriebssystemspezifische Dateien wie `.DS_Store`.
- Nicht gemeinsam benötigte lokale Editor-Konfigurationen.

Die entsprechenden Ausschlüsse werden über `.gitignore` verwaltet.

---

## 16. Entwicklungsstand von MS01

Stand: 03.12.2026

### Kommandozeilenverarbeitung

- [x] Modul `args.c` vorhanden.
- [x] Gemeinsame Argumentstruktur definiert.
- [x] Schnittstellen in den gemeinsamen Header integriert.
- [x] Vollständige Integration der Argumentverarbeitung in das Hauptprogramm abschließend getestet.

### Netzwerkverbindung

- [x] TCP-Verbindungsmodul implementiert.
- [x] Namensauflösung und Verbindungsaufbau implementiert.
- [x] Erreichbarkeit des realen Gameservers bestätigt.
- [x] Kompilierung von `connection.c` erfolgreich.
- [x] Separates Testmodul vorhanden.
- [x] Abschließender separater Verbindungstest nach der Headerumstellung bestätigt.

### Protokollimplementierung

- [x] Modul `performConnection.c` vorhanden.
- [x] Gemeinsame Schnittstelle definiert.
- [x] Prolog manuell am realen Gameserver untersucht.
- [x] Beide Server-Spielernummern erfolgreich getestet.
- [x] Spielfarben untersucht.
- [x] FIELD-Koordinaten und Übertragungsreihenfolge bestätigt.
- [x] Timeout-Verhalten untersucht.
- [x] Vollständige Prolog-Ausführung durch den integrierten C-Client bestätigt.
- [x] Farbzuordnung durch ausgeführte Spielzüge abschließend bestätigt.

### Zeilenpuffer und Debugging

- [x] Modul `Zeilenpuffer.c` vorhanden.
- [x] Schnittstelle `readLine()` definiert.
- [x] Gemeinsames Debug-Makro integriert.
- [x] Fehlerausgabe über `stderr` vorgesehen.

### Headerstruktur und Dokumentation

- [x] Gemeinsame Headerdatei `sysprakClient.h` eingeführt.
- [x] Netzwerkmodul auf den gemeinsamen Header umgestellt.
- [x] Argumentmodul auf den gemeinsamen Header umgestellt.
- [x] Zeilenpuffer auf den gemeinsamen Header umgestellt.
- [x] Veraltete Headerdateien aus dem gemeinsamen Repository entfernt.
- [x] Alte Headerabhängigkeiten im Projekt überprüft.
- [x] Protokollergebnisse im gemeinsamen Header dokumentiert.
- [x] README auf den gesamten Meilenstein MS01 ausgerichtet.

### Build-System und Versionsverwaltung

- [x] Gemeinsames Makefile vorhanden.
- [x] Unit-Test-Infrastruktur vorhanden.
- [x] Mock-Server-Infrastruktur vorhanden.
- [x] Headerumstellung mit dem Gruppenstand zusammengeführt.
- [x] Änderungen auf GitLab verfügbar.
- [x] Einstiegspunkt des vollständigen Clients integriert.
- [x] Erfolgreicher Build des vollständigen Clients bestätigt.
- [x] Vollständiger Durchlauf aller Unit- und Mock-Tests bestätigt.

---

## 17. Ausblick auf MS02

Der nächste Meilenstein erweitert den bisherigen Client um zusätzliche Systemprogrammierungsmechanismen.

Die vorgesehenen Erweiterungen umfassen:

- Einlesen einer Konfigurationsdatei.
- Einführung einer gemeinsamen Konfigurationsstruktur.
- Parametrisierbaren Hostnamen und Port.
- Aufteilung in Thinker- und Connector-Prozess mittels `fork()`.
- Verwaltung der Prozesslebensdauer.
- Einführung von Shared Memory.
- Speicherung gemeinsamer Spielinformationen.
- Dynamische Verwaltung der Spielerinformationen.
- Ordnungsgemäße Freigabe von Shared-Memory-Segmenten.
- Vermeidung von Zombie- und Waisenprozessen.

Die modulare Architektur sowie die gemeinsame Headerdatei aus MS01 bilden hierfür die Grundlage.

---

## 18. Projektstatus

MS01 bildet die technische Grundlage für die weitere Entwicklung des Reversi-Clients.

Die einzelnen Module für die Netzwerkverbindung, Kommandozeilenverarbeitung, Prolog-Kommunikation und zeilenorientierte Nachrichtenverarbeitung sind vorhanden. Die gemeinsame Headerstruktur wurde eingeführt und die relevanten Eigenschaften des Gameserver-Protokolls wurden dokumentiert.

Die Headerumstellung und die zugehörigen Protokolluntersuchungen sind abgeschlossen. Der Meilenstein MS01 ist vollständig abgeschlossen.

---

**Systempraktikum – Wintersemester 2026/27**  
**LMU München – Gruppe 03**
