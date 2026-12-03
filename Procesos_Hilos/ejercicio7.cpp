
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

// Variable atomica que permite controlar cuando deben terminar los hilos
atomic<bool> continuar(true);

// Mutex para evitar que los mensajes de los hilos se mezclen
mutex mtx;

// Funcion que obtiene la fecha y hora actual
string obtenerFecha() {

    // Obtenemos el tiempo actual del sistema
    time_t ahora = time(NULL);

    // Creamos una estructura para almacenar la fecha y hora
    struct tm tiempo;

    // Convertimos el tiempo actual a fecha y hora local
    localtime_r(&ahora, &tiempo);

    // Arreglo donde se guardara la fecha con el formato indicado
    char fecha[100];

    // Convertimos la fecha y hora a texto
    strftime(fecha, sizeof(fecha), "%d/%m/%Y %H:%M:%S", &tiempo);

    // Devolvemos la fecha como una cadena de texto
    return string(fecha);
}

// Funcion que muestra la fecha y hora por consola cada 2 segundos
void mostrarFecha() {

    // El hilo continua trabajando mientras la variable sea verdadera
    while (continuar) {

        // Mostramos la fecha actual por pantalla
        cout << "Fecha por consola: " << obtenerFecha() << endl;

        // Esperamos 2 segundos antes de mostrar nuevamente la fecha
        sleep(2);
    }
}

// Funcion que guarda la fecha y hora en un archivo cada 3 segundos
void guardarFecha() {

    // Abrimos o creamos el archivo fechas.txt
    ofstream archivo("fechas.txt");

    // Repetimos mientras la variable continuar sea verdadera
    while (continuar) {

        // Escribimos la fecha actual dentro del archivo
        archivo << "Fecha guardada: " << obtenerFecha() << endl;

        // Forzamos el guardado de la informacion en el archivo
        archivo.flush();

        // Esperamos 3 segundos antes de guardar otra fecha
        sleep(3);
    }

    // Cerramos el archivo cuando termina el hilo
    archivo.close();
}

// Funcion que busca un numero dentro de una parte del vector
void buscarNumero(vector<int>& numeros, int x, int inicio, int fin, int id) {

    // Variable que indica si encontramos el numero
    bool encontrado = false;

    // Recorremos el rango asignado al hilo
    for (int i = inicio; i < fin; i++) {

        // Comprobamos si el numero actual coincide con el buscado
        if (numeros[i] == x) {

            // Indicamos que encontramos el numero
            encontrado = true;

            // Terminamos la busqueda de este hilo
            break;
        }
    }

    // Bloqueamos el mutex para mostrar el resultado sin mezclar mensajes
    mtx.lock();

    // Comprobamos si el numero fue encontrado en el rango del hilo
    if (encontrado)
        cout << "Hilo " << id << ": numero encontrado." << endl;
    else
        cout << "Hilo " << id << ": numero no encontrado." << endl;

    // Liberamos el mutex
    mtx.unlock();
}

int main() {

    // Variable donde el usuario ingresara el numero que desea buscar
    int x;

    // Solicitamos el numero que se buscara en el vector
    cout << "Ingrese el numero que desea buscar: ";
    cin >> x;

    // Creamos el primer proceso hijo
    pid_t hijo1 = fork();

    if (hijo1 == 0) {

        // Creamos un hilo para mostrar la fecha por consola
        thread h1(mostrarFecha);

        // Creamos otro hilo para guardar la fecha en un archivo
        thread h2(guardarFecha);

        // Mantenemos este proceso trabajando durante 21 segundos
        sleep(21);

        // Cambiamos la variable para indicar que los hilos deben terminar
        continuar = false;

        // Esperamos a que termine el hilo que muestra la fecha
        h1.join();

        // Esperamos a que termine el hilo que guarda la fecha
        h2.join();

        // Finalizamos el primer proceso hijo
        exit(0);
    }

    // Creamos el segundo proceso hijo
    pid_t hijo2 = fork();

    if (hijo2 == 0) {

        // Definimos la cantidad de numeros que tendra el vector
        const int N = 10000000;

        // Creamos un vector con 10 millones de posiciones
        vector<int> numeros(N);

        // Inicializamos el generador de numeros aleatorios
        mt19937 generador(time(NULL));

        // Definimos que los numeros aleatorios estaran entre 1 y 1000000
        uniform_int_distribution<int> distribucion(1, 1000000);

        // Llenamos el vector con numeros aleatorios
        for (int i = 0; i < N; i++) {
            numeros[i] = distribucion(generador);
        }

        // Informamos que el vector ya fue generado
        cout << "Array generado con 10 millones de numeros." << endl;

        // Creamos el primer hilo para buscar en la primera mitad del vector
        thread h1(buscarNumero, ref(numeros), x, 0, N / 2, 1);

        // Creamos el segundo hilo para buscar en la segunda mitad del vector
        thread h2(buscarNumero, ref(numeros), x, N / 2, N, 2);

        // Esperamos a que termine la busqueda del primer hilo
        h1.join();

        // Esperamos a que termine la busqueda del segundo hilo
        h2.join();

        // Finalizamos el segundo proceso hijo
        exit(0);
    }

    // El padre espera a que termine el primer proceso hijo
    waitpid(hijo1, NULL, 0);

    // El padre espera a que termine el segundo proceso hijo
    waitpid(hijo2, NULL, 0);

    // Mostramos el mensaje final cuando ambos hijos terminaron
    cout << "Programa finalizado." << endl;

    return 0; // Finalizamos el programa principal
}
