
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    // Arreglo para guardar los PID de los 3 hijos
    pid_t hijos[3];

    // Repetimos 3 veces para crear los procesos hijos
    for (int i = 0; i < 3; i++) {

        // Creamos un nuevo proceso hijo
        hijos[i] = fork();

        // Si fork devuelve 0, estamos dentro del proceso hijo
        if (hijos[i] == 0) {

            // Inicializamos los números aleatorios usando el tiempo y el PID
            srand(time(NULL) + getpid());

            // Generamos un tiempo aleatorio entre 1 y 3 segundos
            int tiempo = rand() % 3 + 1;

            // Mostramos los datos del proceso hijo
            cout << "\nHijo " << i + 1 << endl;
            cout << "Mi PID: " << getpid() << endl;
            cout << "PID de mi padre: " << getppid() << endl;
            cout << "Dormire: " << tiempo << " segundos" << endl;

            // El proceso hijo espera el tiempo generado
            sleep(tiempo);

            // Finalizamos el hijo enviando un código de salida diferente
            exit(10 + i);
        }
    }

    // El proceso padre espera a que terminen sus hijos
    cout << "\nPADRE: Esperando a los hijos..." << endl;

    // Repetimos 3 veces para recoger la finalización de cada hijo
    for (int i = 0; i < 3; i++) {

        int estado;

        // Esperamos al siguiente hijo que termine y obtenemos su PID
        pid_t terminado = wait(&estado);

        // Mostramos información del proceso que terminó
        cout << "\nProceso finalizado:" << endl;
        cout << "PID: " << terminado << endl;

        // Obtenemos y mostramos el código de salida del hijo
        cout << "Codigo de salida: "
             << WEXITSTATUS(estado) << endl;
    }

    // Indicamos que todos los procesos hijos terminaron
    cout << "\nTodos los hijos terminaron." << endl;

    return 0; // Finalizamos el programa principal
}
