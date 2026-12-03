
#include <iostream>
#include <thread>
#include <semaphore.h>
#include <unistd.h>
#include <mutex>

using namespace std;

// Semaforo que controla los espacios disponibles del estacionamiento
sem_t estacionamiento;

// Mutex para evitar que varios hilos muestren mensajes al mismo tiempo
mutex mtx;

// Funcion que representa el comportamiento de cada auto
void autoEstacionar(int id) {

    // El auto espera hasta que exista un espacio disponible
    sem_wait(&estacionamiento);

    // Bloqueamos el mutex para mostrar el mensaje sin interrupciones
    mtx.lock();
    cout << "Auto " << id << " estacionado" << endl;
    mtx.unlock();

    // Simulamos que el auto permanece estacionado durante 2 segundos
    sleep(2);

    // Bloqueamos el mutex para mostrar que el auto esta saliendo
    mtx.lock();
    cout << "Auto " << id << " saliendo" << endl;
    mtx.unlock();

    // Liberamos el espacio para que otro auto pueda estacionar
    sem_post(&estacionamiento);
}

int main() {

    // Creamos un arreglo para almacenar los 8 hilos de los autos
    thread autos[8];

    // Inicializamos el semaforo con 3 espacios disponibles
    sem_init(&estacionamiento, 0, 3);

    // Creamos los 8 hilos y asignamos un identificador a cada auto
    for (int i = 0; i < 8; i++) {
        autos[i] = thread(autoEstacionar, i + 1);
    }

    // Esperamos a que los 8 autos terminen su ejecucion
    for (int i = 0; i < 8; i++) {
        autos[i].join();
    }

    // Destruimos el semaforo cuando ya no se necesita
    sem_destroy(&estacionamiento);

    return 0; // Finalizamos el programa
}
