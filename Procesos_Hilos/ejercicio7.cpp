#include <iostream>
#include <thread>
#include <unistd.h>
#include <sys/wait.h>
#include <vector>
#include <ctime>
#include <fstream>
#include <random>
#include <atomic>
#include <mutex>

using namespace std;

atomic<bool> continuar(true);
mutex mtx;

string obtenerFecha() {
    time_t ahora = time(NULL);
    struct tm tiempo;
    localtime_r(&ahora, &tiempo);

    char fecha[100];
    strftime(fecha, sizeof(fecha), "%d/%m/%Y %H:%M:%S", &tiempo);

    return string(fecha);
}

void mostrarFecha() {
    while (continuar) {
        cout << "Fecha por consola: " << obtenerFecha() << endl;
        sleep(2);
    }
}

void guardarFecha() {
    ofstream archivo("fechas.txt");

    while (continuar) {
        archivo << "Fecha guardada: " << obtenerFecha() << endl;
        archivo.flush();
        sleep(3);
    }

    archivo.close();
}

void buscarNumero(vector<int>& numeros, int x, int inicio, int fin, int id) {
    bool encontrado = false;

    for (int i = inicio; i < fin; i++) {
        if (numeros[i] == x) {
            encontrado = true;
            break;
        }
    }

    mtx.lock();

    if (encontrado)
        cout << "Hilo " << id << ": numero encontrado." << endl;
    else
        cout << "Hilo " << id << ": numero no encontrado." << endl;

    mtx.unlock();
}

int main() {
    int x;

    cout << "Ingrese el numero que desea buscar: ";
    cin >> x;

    pid_t hijo1 = fork();

    if (hijo1 == 0) {
        thread h1(mostrarFecha);
        thread h2(guardarFecha);

        sleep(21);

        continuar = false;

        h1.join();
        h2.join();

        exit(0);
    }

    pid_t hijo2 = fork();

    if (hijo2 == 0) {
        const int N = 10000000;

        vector<int> numeros(N);

        mt19937 generador(time(NULL));
        uniform_int_distribution<int> distribucion(1, 1000000);

        for (int i = 0; i < N; i++) {
            numeros[i] = distribucion(generador);
        }

        cout << "Array generado con 10 millones de numeros." << endl;

        thread h1(buscarNumero, ref(numeros), x, 0, N / 2, 1);
        thread h2(buscarNumero, ref(numeros), x, N / 2, N, 2);

        h1.join();
        h2.join();

        exit(0);
    }

    waitpid(hijo1, NULL, 0);
    waitpid(hijo2, NULL, 0);

    cout << "Programa finalizado." << endl;

    return 0;
}
