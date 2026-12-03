#include <iostream>
#include <thread>
#include <mutex>

using namespace std;

const long long N = 100000000;
double pi = 0;
mutex mtx;

void calcular(int inicio, int fin) {
    double suma = 0;

    for (int i = inicio; i < fin; i++) {
        if (i % 2 == 0)
            suma += 1.0 / (2 * i + 1);
        else
            suma -= 1.0 / (2 * i + 1);
    }

    mtx.lock();
    pi += suma;
    mtx.unlock();
}

int main() {
    thread hilos[4];

    for (int i = 0; i < 4; i++) {
        int inicio = i * (N / 4);
        int fin = (i + 1) * (N / 4);

        hilos[i] = thread(calcular, inicio, fin);
    }

    for (int i = 0; i < 4; i++) {
        hilos[i].join();
    }

    pi *= 4;

    cout << "Cantidad de hilos utilizados: 4" << endl;
    cout << "Valor aproximado de PI: " << pi << endl;

    return 0;
}
