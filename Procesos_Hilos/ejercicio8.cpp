#include <iostream>
#include <thread>
#include <mutex>
#include <semaphore.h>
#include <cstdlib>
#include <ctime>
#include <unistd.h>

using namespace std;

const int TAM = 5;

int buffer[TAM];
int entrada = 0;
int salida = 0;

sem_t vacios;
sem_t llenos;
mutex mtx;

void productor(int id) {
    for (int i = 0; i < 10; i++) {
        int numero = rand() % 100 + 1;

        sem_wait(&vacios);

        mtx.lock();

        buffer[entrada] = numero;

        cout << "Productor " << id << " inserto: " << numero << endl;

        entrada = (entrada + 1) % TAM;

        mtx.unlock();

        sem_post(&llenos);

        usleep(200000);
    }
}

void consumidor(int id) {
    for (int i = 0; i < 10; i++) {
        sem_wait(&llenos);

        mtx.lock();

        int numero = buffer[salida];

        cout << "Consumidor " << id << " extrajo: " << numero << endl;

        salida = (salida + 1) % TAM;

        mtx.unlock();

        sem_post(&vacios);

        usleep(300000);
    }
}

int main() {
    srand(time(NULL));

    sem_init(&vacios, 0, 5);
    sem_init(&llenos, 0, 0);

    thread p1(productor, 1);
    thread p2(productor, 2);

    thread c1(consumidor, 1);
    thread c2(consumidor, 2);

    p1.join();
    p2.join();

    c1.join();
    c2.join();

    sem_destroy(&vacios);
    sem_destroy(&llenos);

    cout << "Todos los productores y consumidores terminaron." << endl;

    return 0;
}
