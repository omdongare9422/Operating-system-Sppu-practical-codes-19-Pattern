#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd, fd1;
    char *myfifo = "myfifo";
    char *myfifo1 = "myfifo1";

    char buf[1024], ch[400];
    int words = 0, characters = 0, lines = 1;
    FILE *fp;

    // Create FIFO for returning result
    mkfifo(myfifo1, 0777);

    // Step 1: Read the message from process 1
    fd = open(myfifo, O_RDONLY);
    read(fd, buf, sizeof(buf));
    printf("\nMessage received from Process 1:\n%s\n", buf);

    // Step 2: Count characters, words, and lines
    for (int i = 0; buf[i] != '\0'; i++) {
        if (buf[i] == ' ' || buf[i] == '\t' || buf[i] == '\n')
            words++;
        if (buf[i] == '\n')
            lines++;
        characters++;
    }

    if (characters > 0)
        words++;

    printf("\nTotal Words     : %d", words);
    printf("\nTotal Lines     : %d", lines);
    printf("\nTotal Characters: %d\n", characters);

    // Step 3: Write result to a text file
    fp = fopen("test.txt", "w");
    fprintf(fp, "Total Words     : %d\n", words);
    fprintf(fp, "Total Lines     : %d\n", lines);
    fprintf(fp, "Total Characters: %d\n", characters);
    fclose(fp);

    // Step 4: Read file content and send to process 1
    fp = fopen("test.txt", "r");
    fread(ch, sizeof(char), sizeof(ch), fp);
    fclose(fp);

    close(fd);
    unlink(myfifo);

    fd1 = open(myfifo1, O_WRONLY);
    write(fd1, ch, strlen(ch));
    close(fd1);

    return 0;
}

