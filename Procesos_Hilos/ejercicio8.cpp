
#include <iostream>
#include <thread>
#include <mutex>
#include <semaphore.h>
#include <cstdlib>
#include <ctime>
#include <unistd.h>

using namespace std;

// Definimos la capacidad maxima del buffer
const int TAM = 5;

// Arreglo que almacena los numeros producidos
int buffer[TAM];

// Variables que indican donde insertar y extraer elementos
int entrada = 0;
int salida = 0;

// Semaforo que controla los espacios vacios del buffer
sem_t vacios;

// Semaforo que controla los elementos disponibles para consumir
sem_t llenos;

// Mutex para proteger el acceso al buffer
mutex mtx;

// Funcion que representa el trabajo de cada productor
void productor(int id) {

    // Cada productor realizara 10 inserciones
    for (int i = 0; i < 10; i++) {

        // Generamos un numero aleatorio entre 1 y 100
        int numero = rand() % 100 + 1;

        // Esperamos hasta que exista un espacio vacio
        sem_wait(&vacios);

        // Bloqueamos el mutex para modificar el buffer
        mtx.lock();

        // Insertamos el numero en la posicion de entrada
        buffer[entrada] = numero;

        // Mostramos el numero que acaba de insertar el productor
        cout << "Productor " << id << " inserto: " << numero << endl;

        // Avanzamos la posicion de entrada de forma circular
        entrada = (entrada + 1) % TAM;

        // Liberamos el mutex
        mtx.unlock();

        // Indicamos que ahora existe un elemento disponible
        sem_post(&llenos);

        // Esperamos 200 milisegundos antes de producir otro numero
        usleep(200000);
    }
}

// Funcion que representa el trabajo de cada consumidor
void consumidor(int id) {

    // Cada consumidor realizara 10 extracciones
    for (int i = 0; i < 10; i++) {

        // Esperamos hasta que exista un elemento disponible
        sem_wait(&llenos);

        // Bloqueamos el mutex para acceder al buffer
        mtx.lock();

        // Obtenemos el numero almacenado en la posicion de salida
        int numero = buffer[salida];

        // Mostramos el numero que acaba de extraer el consumidor
        cout << "Consumidor " << id << " extrajo: " << numero << endl;

        // Avanzamos la posicion de salida de forma circular
        salida = (salida + 1) % TAM;

        // Liberamos el mutex
        mtx.unlock();

        // Indicamos que ahora existe un espacio vacio disponible
        sem_post(&vacios);

        // Esperamos 300 milisegundos antes de consumir otro numero
        usleep(300000);
    }
}

int main() {

    // Inicializamos el generador de numeros aleatorios
    srand(time(NULL));

    // Inicializamos el semaforo con 5 espacios vacios
    sem_init(&vacios, 0, 5);

    // Inicializamos el semaforo con 0 elementos disponibles
    sem_init(&llenos, 0, 0);

    // Creamos dos hilos productores
    thread p1(productor, 1);
    thread p2(productor, 2);

    // Creamos dos hilos consumidores
    thread c1(consumidor, 1);
    thread c2(consumidor, 2);

    // Esperamos a que terminen los dos productores
    p1.join();
    p2.join();

    // Esperamos a que terminen los dos consumidores
    c1.join();
    c2.join();

    // Destruimos los semaforos porque ya no se necesitan
    sem_destroy(&vacios);
    sem_destroy(&llenos);

    // Mostramos el mensaje de finalizacion
    cout << "Todos los productores y consumidores terminaron." << endl;

    return 0; // Finalizamos el programa
}
