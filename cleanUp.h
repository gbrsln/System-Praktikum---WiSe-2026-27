#ifndef CLEANUP_H
#define CLEANUP_H

#include <sys/types.h>
#include <stddef.h>

// Shared Memory vom lokalen Adressraum trennen
int detachSharedMemory(void **address);

// SHM-Segment zur Entfernung markieren
int removeSharedMemory(int *shmid);

// Socket oder Pipe schließen
int closeDescriptor(int *fd);

// Kompatibilität mit bisherigen Aufrufen
int closeFileDescriptor(int *fd);

// Terminierungsstatus des Connectors abholen
int waitForConnector(pid_t pid, int *status); 

// Signalbehandlung
int installCleanupSignals(void);

// Überprüfung der Programmbeendigung
int cleanupRequested(void); 

// Verbleibende Shared-Memory-Segmente entfernen
int removeRemainingSegments(int *ids[], size_t count);

#endif
