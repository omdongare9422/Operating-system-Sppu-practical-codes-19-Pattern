#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int main() {
    int fd, fd1;
    char *myfifo = "myfifo";
    char *myfifo1 = "myfifo1";
    char buf[1024];

    // Create two named pipes (FIFOs)
    mkfifo(myfifo, 0666);
    mkfifo(myfifo1, 0777);

    // Step 1: Write input sentence to myfifo
    fd = open(myfifo, O_WRONLY);

    printf("Enter a sentence: ");
    fgets(buf, sizeof(buf), stdin);
    write(fd, buf, sizeof(buf));
    close(fd);

    // Step 2: Read the response from myfifo1
    fd1 = open(myfifo1, O_RDONLY);
    read(fd1, buf, sizeof(buf));
    printf("\n--- Process 1 received the following analysis ---\n");
    printf("%s\n", buf);

    close(fd1);

    // Cleanup (optional)
    unlink(myfifo);
    unlink(myfifo1);

    return 0;
}

