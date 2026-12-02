#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    pid_t hijos[3];

    for (int i = 0; i < 3; i++) {
        hijos[i] = fork();

        if (hijos[i] == 0) {
            srand(time(NULL) + getpid());

            int tiempo = rand() % 3 + 1;

            cout << "\nHijo " << i + 1 << endl;
            cout << "Mi PID: " << getpid() << endl;
            cout << "PID de mi padre: " << getppid() << endl;
            cout << "Dormire: " << tiempo << " segundos" << endl;

            sleep(tiempo);

            exit(10 + i);
        }
    }

    cout << "\nPADRE: Esperando a los hijos..." << endl;

    for (int i = 0; i < 3; i++) {
        int estado;
        pid_t terminado = wait(&estado);

        cout << "\nProceso finalizado:" << endl;
        cout << "PID: " << terminado << endl;
        cout << "Codigo de salida: "
             << WEXITSTATUS(estado) << endl;
    }

    cout << "\nTodos los hijos terminaron." << endl;

    return 0;
}
