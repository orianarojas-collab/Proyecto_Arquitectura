
#include <iostream>
#include <vector>
#include <optional>

using namespace std;

// Definimos colores para mostrar los mensajes en consola
#define VERDE "\033[32m"
#define ROJO "\033[31m"
#define AZUL "\033[34m"
#define RESET "\033[0m"

// Creamos una clase generica que puede almacenar diferentes tipos de datos
template <typename T>
class Slotmap {
private:

    // Estructura que representa cada espacio de memoria
    struct Slot {

        // Almacena un valor o queda vacio si no contiene ningun dato
        optional<T> valor;

        // Numero que permite identificar las diferentes versiones del espacio
        size_t generacion = 1;

        // Guarda el indice del siguiente espacio libre
        size_t siguiente = -1;
    };

    // Vector que almacena todos los espacios de memoria
    vector<Slot> memoria;

    // Guarda el indice del primer espacio disponible
    size_t primeroLibre = -1;

public:

    // Estructura que identifica un elemento mediante su indice y generacion
    struct Handle {
        size_t indice;
        size_t generacion;
    };

    // Funcion que inserta un nuevo elemento en la memoria
    Handle insert(T valor) {

        // Variable que almacenara la posicion donde se insertara el elemento
        size_t indice;

        // Comprobamos si existe algun espacio libre para reutilizar
        if (primeroLibre != -1) {

            // Utilizamos el primer espacio libre disponible
            indice = primeroLibre;

            // Actualizamos el siguiente espacio libre
            primeroLibre = memoria[indice].siguiente;

        } else {

            // Si no hay espacios libres, utilizamos una nueva posicion
            indice = memoria.size();

            // Agregamos un nuevo espacio al vector
            memoria.push_back(Slot());
        }

        // Guardamos el nuevo valor en el espacio seleccionado
        memoria[indice].valor = valor;

        // Devolvemos el identificador del elemento insertado
        return {indice, memoria[indice].generacion};
    }

    // Funcion que elimina un elemento de la memoria
    void erase(Handle h) {

        // Comprobamos que el indice exista dentro del vector
        if (h.indice >= memoria.size())
            return;

        // Obtenemos una referencia al espacio que queremos eliminar
        Slot& s = memoria[h.indice];

        // Verificamos que la generacion coincida y que el espacio este ocupado
        if (s.generacion != h.generacion || !s.valor)
            return;

        // Eliminamos el valor almacenado
        s.valor.reset();

        // Aumentamos la generacion para invalidar identificadores anteriores
        s.generacion++;

        // Conectamos este espacio con la lista de espacios libres
        s.siguiente = primeroLibre;

        // Actualizamos el primer espacio libre
        primeroLibre = h.indice;
    }

    // Funcion que permite obtener un elemento mediante su identificador
    T* get(Handle h) {

        // Comprobamos que el indice se encuentre dentro del vector
        if (h.indice >= memoria.size())
            return nullptr;

        // Obtenemos una referencia al espacio solicitado
        Slot& s = memoria[h.indice];

        // Verificamos que el identificador sea valido y que tenga un valor
        if (s.generacion != h.generacion || !s.valor)
            return nullptr;

        // Devolvemos la direccion del valor almacenado
        return &(*s.valor);
    }

    // Funcion que libera toda la memoria utilizada por el Slotmap
    void destroy() {

        // Eliminamos todos los espacios almacenados en el vector
        memoria.clear();

        // Reiniciamos el indicador de espacios libres
        primeroLibre = -1;

        // Mostramos un mensaje indicando que la memoria fue liberada
        cout << ROJO << "Memoria liberada." << RESET << endl;
    }

    // Funcion que muestra el estado de todos los espacios de memoria
    void visualizarMemoria() {

        // Mostramos el titulo del visualizador en color azul
        cout << AZUL << "\n--- VISUALIZADOR DE MEMORIA ---\n" << RESET;

        // Recorremos todos los espacios del vector
        for (size_t i = 0; i < memoria.size(); i++) {

            // Comprobamos si el espacio contiene un valor
            if (memoria[i].valor) {

                // Mostramos el espacio ocupado en color verde
                cout << VERDE << "[ SLOT " << i << " OCUPADO ] ";

                // Mostramos el valor almacenado
                cout << *memoria[i].valor << RESET << endl;

            } else {

                // Mostramos el espacio libre en color rojo
                cout << ROJO << "[ SLOT " << i << " LIBRE ]";

                // Restauramos el color normal de la consola
                cout << RESET << endl;
            }
        }

        // Mostramos la linea final del visualizador
        cout << AZUL << "-------------------------------\n" << RESET;
    }
};

int main() {

    // Creamos un Slotmap que almacenara datos de tipo entero
    Slotmap<int> memoria;

    // Insertamos tres elementos y guardamos sus identificadores
    auto a = memoria.insert(10);
    auto b = memoria.insert(20);
    auto c = memoria.insert(30);

    // Indicamos que los elementos fueron insertados
    cout << "Elementos insertados." << endl;

    // Mostramos el estado actual de la memoria
    memoria.visualizarMemoria();

    // Eliminamos el elemento identificado por b
    memoria.erase(b);

    // Mostramos un mensaje de eliminacion
    cout << "\nElemento eliminado." << endl;

    // Volvemos a mostrar el estado de la memoria
    memoria.visualizarMemoria();

    // Obtenemos la direccion del valor identificado por a
    int* valor = memoria.get(a);

    // Comprobamos que el elemento exista antes de mostrarlo
    if (valor != nullptr)
        cout << "\nElemento obtenido: " << *valor << endl;

    // Insertamos un nuevo elemento que puede reutilizar el espacio liberado
    auto d = memoria.insert(40);

    // Mostramos el nuevo elemento insertado
    cout << "\nNuevo elemento insertado: " << *memoria.get(d) << endl;

    // Visualizamos nuevamente el estado de la memoria
    memoria.visualizarMemoria();

    // Liberamos todos los espacios de memoria del Slotmap
    memoria.destroy();

    return 0; // Finalizamos el programa
}
