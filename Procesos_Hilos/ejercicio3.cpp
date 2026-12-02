#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

mutex mtx;
long long totalPrimos = 0;

bool esPrimo(int numero) {
    if (numero < 2)
        return false;

    for (int i = 2; i * i <= numero; i++) {
        if (numero % i == 0)
            return false;
    }

    return true;
}

void contarPrimos(vector<int>& numeros, int inicio, int fin) {
    int contador = 0;

    for (int i = inicio; i < fin; i++) {
        if (esPrimo(numeros[i])) {
            contador++;
        }
    }

    mtx.lock();
    totalPrimos += contador;
    mtx.unlock();
}

int main() {
    const int N = 10000000;

    vector<int> numeros(N);

    srand(time(NULL));

    for (int i = 0; i < N; i++) {
        numeros[i] = rand() % 1000000 + 1;
    }

    thread hilos[4];

    int cantidad = N / 4;

    for (int i = 0; i < 4; i++) {
        int inicio = i * cantidad;
        int fin = inicio + cantidad;

        hilos[i] = thread(contarPrimos, ref(numeros), inicio, fin);
    }

    for (int i = 0; i < 4; i++) {
        hilos[i].join();
    }

    cout << "Cantidad de numeros generados: " << N << endl;
    cout << "Cantidad de hilos utilizados: 4" << endl;
    cout << "Cantidad total de numeros primos: "
         << totalPrimos << endl;

    return 0;
}
