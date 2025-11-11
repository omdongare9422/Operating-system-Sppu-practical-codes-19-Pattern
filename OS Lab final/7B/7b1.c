#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

int main() {
    key_t key;
    int shmid;
    char *str;

    // Create a unique key
    key = ftok("shmfile", 65);

    // Create a shared memory segment (size 1024 bytes)
    shmid = shmget(key, 1024, 0666 | IPC_CREAT);

    // Attach the shared memory segment to our address space
    str = (char*) shmat(shmid, NULL, 0);

    printf("Enter a message to write in shared memory: ");
    fgets(str, 1024, stdin);

    printf("Data written in memory: %s\n", str);

    // Detach from shared memory
    shmdt(str);

    printf("Server: Message written successfully.\n");

    return 0;
}

