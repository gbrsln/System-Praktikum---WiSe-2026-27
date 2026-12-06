#include "sysprakClient.h"

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SEGMENT_PERMISSIONS 0600

GameData *createGameSegment(void) {
    int segmentId = shmget(IPC_PRIVATE, sizeof(GameData), IPC_CREAT | SEGMENT_PERMISSIONS);
    if (segmentId == -1) {
        perror("Hauptsegment anlegen (shmget)");
        return NULL;
    }

    GameData *game = shmat(segmentId, NULL, 0);
    if (game == (void *) -1) {
        perror("Hauptsegment anhängen (shmat)");
        removeSegment(segmentId);
        return NULL;
    }

    game->gameSegmentId = segmentId;
    return game;
}

int removeSegment(int segmentId) {
    if (shmctl(segmentId, IPC_RMID, NULL) == -1) {
        perror("Segment entfernen (shmctl)");
        return -1;
    }
    return 0;
}
