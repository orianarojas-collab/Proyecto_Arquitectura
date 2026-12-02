#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

int main() {
    int numeros[10] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};

    int tuberia1[2];
    int tuberia2[2];

    pipe(tuberia1);
    pipe(tuberia2);

    pid_t hijo = fork();

    if (hijo == 0) {
        close(tuberia1[1]);
        close(tuberia2[0]);

        int datos[10];

        read(tuberia1[0], datos, sizeof(datos));

        int suma = 0;

        for (int i = 0; i < 10; i++) {
            suma += datos[i];
        }

        double promedio = suma / 10.0;

        cout << "Hijo: Recibi los 10 numeros." << endl;
        cout << "Hijo: Calculando el promedio..." << endl;

        write(tuberia2[1], &promedio, sizeof(promedio));

        close(tuberia1[0]);
        close(tuberia2[1]);

    } else {
        close(tuberia1[0]);
        close(tuberia2[1]);

        write(tuberia1[1], numeros, sizeof(numeros));

        double promedio;

        read(tuberia2[0], &promedio, sizeof(promedio));

        cout << "PADRE: Envie los siguientes numeros:" << endl;

        for (int i = 0; i < 10; i++) {
            cout << numeros[i] << " ";
        }

        cout << "\nPromedio recibido del hijo: "
             << promedio << endl;

        close(tuberia1[1]);
        close(tuberia2[0]);

        wait(NULL);
    }

    return 0;
}
