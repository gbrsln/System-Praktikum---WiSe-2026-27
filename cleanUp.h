#ifndef CLEANUP_H
#define CLEANUP_H

#include <sys/types.h>

int detachSharedMemory(void **address); // Shared Memory vom lokalen Adressraum trennen

int removeSharedMemory(int *shmid); // SHM-Segment zur Entfernung markieren

int closeDescriptor(int *fd); // Socket oder Pipe schließen

int waitForConnector(pid_t pid, int *status); // Terminierungsstatus des Connectors abholen

#endif