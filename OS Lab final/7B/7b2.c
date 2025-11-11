#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

int main() {
    key_t key;
    int shmid;
    char *str;

    // Use the same key as server
    key = ftok("shmfile", 65);

    // Locate the shared memory segment
    shmid = shmget(key, 1024, 0666);

    // Attach the shared memory segment
    str = (char*) shmat(shmid, NULL, 0);

    printf("Data read from shared memory: %s\n", str);

    // Detach from shared memory
    shmdt(str);

    // Remove the shared memory segment
    shmctl(shmid, IPC_RMID, NULL);

    printf("Client: Shared memory deleted.\n");

    return 0;
}

