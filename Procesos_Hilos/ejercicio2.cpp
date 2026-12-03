

#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

int main() {

    // Arreglo que contiene los 10 numeros que se enviaran al hijo
    int numeros[10] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};

    // Creamos dos tuberias para la comunicacion entre padre e hijo
    int tuberia1[2];
    int tuberia2[2];

    // Inicializamos las dos tuberias
    pipe(tuberia1);
    pipe(tuberia2);

    // Creamos un proceso hijo
    pid_t hijo = fork();

    if (hijo == 0) {

        // Cerramos el extremo de escritura de la primera tuberia
        close(tuberia1[1]);

        // Cerramos el extremo de lectura de la segunda tuberia
        close(tuberia2[0]);

        // Arreglo donde el hijo recibira los 10 numeros
        int datos[10];

        // Leemos los numeros enviados por el padre
        read(tuberia1[0], datos, sizeof(datos));

        // Variable para acumular la suma de los numeros
        int suma = 0;

        // Recorremos el arreglo para sumar los 10 numeros
        for (int i = 0; i < 10; i++) {
            suma += datos[i];
        }

        // Calculamos el promedio dividiendo la suma entre 10
        double promedio = suma / 10.0;

        // Mostramos mensajes del proceso hijo
        cout << "Hijo: Recibi los 10 numeros." << endl;
        cout << "Hijo: Calculando el promedio..." << endl;

        // Enviamos el promedio calculado al proceso padre
        write(tuberia2[1], &promedio, sizeof(promedio));

        // Cerramos los extremos de las tuberias que utilizamos
        close(tuberia1[0]);
        close(tuberia2[1]);

    } else {

        // Cerramos el extremo de lectura de la primera tuberia
        close(tuberia1[0]);

        // Cerramos el extremo de escritura de la segunda tuberia
        close(tuberia2[1]);

        // Enviamos los 10 numeros al proceso hijo
        write(tuberia1[1], numeros, sizeof(numeros));

        // Variable donde recibiremos el promedio calculado
        double promedio;

        // Recibimos el promedio enviado por el hijo
        read(tuberia2[0], &promedio, sizeof(promedio));

        // Mostramos los numeros enviados al proceso hijo
        cout << "PADRE: Envie los siguientes numeros:" << endl;

        // Recorremos el arreglo para mostrar sus elementos
        for (int i = 0; i < 10; i++) {
            cout << numeros[i] << " ";
        }

        // Mostramos el promedio recibido del hijo
        cout << "\nPromedio recibido del hijo: "
             << promedio << endl;

        // Cerramos los extremos de las tuberias utilizadas por el padre
        close(tuberia1[1]);
        close(tuberia2[0]);

        // Esperamos a que termine el proceso hijo
        wait(NULL);
    }

    return 0; // Finalizamos el programa
}
