#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;

    printf("Proceso 1\n");

    pid = fork();

    if (pid == 0) {
        execlp("ls", "ls", "-l", NULL);
        exit(1);
    }

    wait(NULL);

    pid = fork();

    if (pid == 0) {
        execlp("touch", "touch", "texto.txt", NULL);
        exit(1);
    }

    wait(NULL);

    pid = fork();

    if (pid == 0) {
        execlp("cat", "cat", "ejercicio5.c", NULL);
        exit(1);
    }

    wait(NULL);

    return 0;
}

