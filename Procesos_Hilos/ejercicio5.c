
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;

    // Mostramos el inicio del programa
    printf("Proceso 1\n");

    // Creamos el primer proceso hijo
    pid = fork();

    if (pid == 0) {
        // El hijo ejecuta el comando ls -l
        execlp("ls", "ls", "-l", NULL);
        exit(1);
    }

    wait(NULL);

    // Creamos el segundo proceso hijo
    pid = fork();

    if (pid == 0) {
        // El hijo crea el archivo texto.txt
        execlp("touch", "touch", "texto.txt", NULL);
        exit(1);
    }

    wait(NULL);

    // Creamos el tercer proceso hijo
    pid = fork();

    if (pid == 0) {
        // El hijo muestra el contenido del código
        execlp("cat", "cat", "ejercicio5.c", NULL);
        exit(1);
    }

    wait(NULL);

    return 0;
}
