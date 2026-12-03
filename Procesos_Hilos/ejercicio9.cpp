#include <iostream>
#include <vector>
#include <optional>

using namespace std;

#define VERDE "\033[32m"
#define ROJO "\033[31m"
#define AZUL "\033[34m"
#define RESET "\033[0m"

template <typename T>
class Slotmap {
private:
    struct Slot {
        optional<T> valor;
        size_t generacion = 1;
        size_t siguiente = -1;
    };

    vector<Slot> memoria;
    size_t primeroLibre = -1;

public:

    struct Handle {
        size_t indice;
        size_t generacion;
    };

    Handle insert(T valor) {
        size_t indice;

        if (primeroLibre != -1) {
            indice = primeroLibre;
            primeroLibre = memoria[indice].siguiente;
        } else {
            indice = memoria.size();
            memoria.push_back(Slot());
        }

        memoria[indice].valor = valor;

        return {indice, memoria[indice].generacion};
    }

    void erase(Handle h) {
        if (h.indice >= memoria.size())
            return;

        Slot& s = memoria[h.indice];

        if (s.generacion != h.generacion || !s.valor)
            return;

        s.valor.reset();
        s.generacion++;

        s.siguiente = primeroLibre;
        primeroLibre = h.indice;
    }

    T* get(Handle h) {
        if (h.indice >= memoria.size())
            return nullptr;

        Slot& s = memoria[h.indice];

        if (s.generacion != h.generacion || !s.valor)
            return nullptr;

        return &(*s.valor);
    }

    void destroy() {
        memoria.clear();
        primeroLibre = -1;

        cout << ROJO << "Memoria liberada." << RESET << endl;
    }

    void visualizarMemoria() {
        cout << AZUL << "\n--- VISUALIZADOR DE MEMORIA ---\n" << RESET;

        for (size_t i = 0; i < memoria.size(); i++) {
            if (memoria[i].valor) {
                cout << VERDE << "[ SLOT " << i << " OCUPADO ] ";
                cout << *memoria[i].valor << RESET << endl;
            } else {
                cout << ROJO << "[ SLOT " << i << " LIBRE ]";
                cout << RESET << endl;
            }
        }

        cout << AZUL << "-------------------------------\n" << RESET;
    }
};

int main() {
    Slotmap<int> memoria;

    auto a = memoria.insert(10);
    auto b = memoria.insert(20);
    auto c = memoria.insert(30);

    cout << "Elementos insertados." << endl;

    memoria.visualizarMemoria();

    memoria.erase(b);

    cout << "\nElemento eliminado." << endl;

    memoria.visualizarMemoria();

    int* valor = memoria.get(a);

    if (valor != nullptr)
        cout << "\nElemento obtenido: " << *valor << endl;

    auto d = memoria.insert(40);

    cout << "\nNuevo elemento insertado: " << *memoria.get(d) << endl;

    memoria.visualizarMemoria();

    memoria.destroy();

    return 0;
}

