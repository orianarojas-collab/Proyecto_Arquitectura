
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// Mutex para proteger el acceso a la variable compartida
mutex mtx;

// Variable global que almacena la cantidad total de numeros primos
long long totalPrimos = 0;

// Funcion que verifica si un numero es primo
bool esPrimo(int numero) {

    // Los numeros menores que 2 no son primos
    if (numero < 2)
        return false;

    // Comprobamos si el numero tiene algun divisor
    for (int i = 2; i * i <= numero; i++) {

        // Si el residuo es 0, el numero no es primo
        if (numero % i == 0)
            return false;
    }

    // Si no encontramos divisores, el numero es primo
    return true;
}

// Funcion que cuenta los numeros primos de una parte del arreglo
void contarPrimos(vector<int>& numeros, int inicio, int fin) {

    // Contador local para almacenar los primos encontrados
    int contador = 0;

    // Recorremos el rango de numeros asignado al hilo
    for (int i = inicio; i < fin; i++) {

        // Verificamos si el numero actual es primo
        if (esPrimo(numeros[i])) {
            contador++;
        }
    }

    // Bloqueamos el mutex para evitar modificaciones simultaneas
    mtx.lock();

    // Sumamos los primos encontrados al total general
    totalPrimos += contador;

    // Liberamos el mutex para permitir el acceso a otros hilos
    mtx.unlock();
}

int main() {

    // Definimos la cantidad de numeros que vamos a generar
    const int N = 10000000;

    // Creamos un vector para almacenar los 10 millones de numeros
    vector<int> numeros(N);

    // Inicializamos el generador de numeros aleatorios
    srand(time(NULL));

    // Llenamos el vector con numeros aleatorios entre 1 y 1000000
    for (int i = 0; i < N; i++) {
        numeros[i] = rand() % 1000000 + 1;
    }

    // Creamos un arreglo de 4 hilos
    thread hilos[4];

    // Dividimos la cantidad total de numeros entre los 4 hilos
    int cantidad = N / 4;

    // Asignamos una parte del vector a cada hilo
    for (int i = 0; i < 4; i++) {

        // Calculamos la posicion inicial de cada hilo
        int inicio = i * cantidad;

        // Calculamos la posicion final de cada hilo
        int fin = inicio + cantidad;

        // Iniciamos el hilo y le enviamos el vector y su rango de trabajo
        hilos[i] = thread(contarPrimos, ref(numeros), inicio, fin);
    }

    // Esperamos a que los 4 hilos terminen su trabajo
    for (int i = 0; i < 4; i++) {
        hilos[i].join();
    }

    // Mostramos los resultados finales del programa
    cout << "Cantidad de numeros generados: " << N << endl;
    cout << "Cantidad de hilos utilizados: 4" << endl;

    // Mostramos la cantidad total de numeros primos encontrados
    cout << "Cantidad total de numeros primos: "
         << totalPrimos << endl;

    return 0; // Finalizamos el programa
}
