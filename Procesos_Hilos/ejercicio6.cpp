
#include <iostream>
#include <thread>
#include <mutex>

using namespace std;

// Cantidad total de iteraciones que se realizaran para calcular PI
const long long N = 100000000;

// Variable global donde se almacenara el resultado de PI
double pi = 0;

// Mutex para proteger la variable compartida pi
mutex mtx;

// Funcion que calcula una parte de la serie de PI
void calcular(int inicio, int fin) {

    // Variable local para acumular el resultado de cada hilo
    double suma = 0;

    // Recorremos el rango de iteraciones asignado al hilo
    for (int i = inicio; i < fin; i++) {

        // Si el indice es par, sumamos el termino correspondiente
        if (i % 2 == 0)
            suma += 1.0 / (2 * i + 1);

        // Si el indice es impar, restamos el termino correspondiente
        else
            suma -= 1.0 / (2 * i + 1);
    }

    // Bloqueamos el mutex para modificar la variable compartida
    mtx.lock();

    // Sumamos el resultado parcial al valor global de PI
    pi += suma;

    // Liberamos el mutex para permitir el acceso a otros hilos
    mtx.unlock();
}

int main() {

    // Creamos un arreglo para almacenar los 4 hilos
    thread hilos[4];

    // Creamos los 4 hilos y distribuimos las iteraciones
    for (int i = 0; i < 4; i++) {

        // Calculamos la posicion inicial de cada hilo
        int inicio = i * (N / 4);

        // Calculamos la posicion final de cada hilo
        int fin = (i + 1) * (N / 4);

        // Iniciamos el hilo enviandole su rango de trabajo
        hilos[i] = thread(calcular, inicio, fin);
    }

    // Esperamos a que los 4 hilos terminen sus calculos
    for (int i = 0; i < 4; i++) {
        hilos[i].join();
    }

    // Multiplicamos el resultado de la serie por 4 para aproximar PI
    pi *= 4;

    // Mostramos los resultados finales
    cout << "Cantidad de hilos utilizados: 4" << endl;
    cout << "Valor aproximado de PI: " << pi << endl;

    return 0; // Finalizamos el programa
}
