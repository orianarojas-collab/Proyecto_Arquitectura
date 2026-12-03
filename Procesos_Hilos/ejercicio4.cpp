#include <iostream>
#include <thread>
#include <semaphore.h>
#include <unistd.h>
#include <mutex>

using namespace std;

sem_t estacionamiento;
mutex mtx;

void autoEstacionar(int id) {
    sem_wait(&estacionamiento);

    mtx.lock();
    cout << "Auto " << id << " estacionado" << endl;
    mtx.unlock();

    sleep(2);

    mtx.lock();
    cout << "Auto " << id << " saliendo" << endl;
    mtx.unlock();

    sem_post(&estacionamiento);
}

int main() {
    thread autos[8];

    sem_init(&estacionamiento, 0, 3);

    for (int i = 0; i < 8; i++) {
        autos[i] = thread(autoEstacionar, i + 1);
    }

    for (int i = 0; i < 8; i++) {
        autos[i].join();
    }

    sem_destroy(&estacionamiento);

    return 0;
}
