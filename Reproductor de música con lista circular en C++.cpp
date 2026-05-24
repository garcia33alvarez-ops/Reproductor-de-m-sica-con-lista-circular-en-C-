#include <iostream>
#include <string>
#include <conio.h>

using namespace std;

struct Cancion {
    string nombre;
    string artista;
    string duracion;
    Cancion* siguiente;
    Cancion* anterior;
};

Cancion* cabeza = NULL;
int totalCanciones = 0;

void agregarCancion() {
    Cancion* nueva = new Cancion();

    cout << "\n--- AGREGAR CANCION ---\n";
    cout << "Nombre de la cancion: ";
    cin.ignore();
    getline(cin, nueva->nombre);

    cout << "Artista: ";
    getline(cin, nueva->artista);

    cout << "Duracion (ej. 3:45): ";
    getline(cin, nueva->duracion);

    nueva->siguiente = NULL;
    nueva->anterior  = NULL;

    if (cabeza == NULL) {
        cabeza = nueva;
        nueva->siguiente = nueva;
        nueva->anterior  = nueva;
    } else {
        Cancion* ultimo = cabeza->anterior;
        ultimo->siguiente = nueva;
        nueva->anterior   = ultimo;
        nueva->siguiente  = cabeza;
        cabeza->anterior  = nueva;
    }

    totalCanciones++;
    cout << "\nCancion agregada correctamente!\n";
}

void mostrarLista() {
    if (cabeza == NULL) {
        cout << "\nNo hay canciones en la lista.\n";
        return;
    }

    cout << "\n--- LISTA COMPLETA (" << totalCanciones << " canciones) ---\n";
    Cancion* actual = cabeza;
    int numero = 1;

    do {
        cout << numero << ". " << actual->nombre
             << " - " << actual->artista
             << " [" << actual->duracion << "]\n";
        actual = actual->siguiente;
        numero++;
    } while (actual != cabeza);
}

void reproducirPlaylist() {
    if (cabeza == NULL) {
        cout << "\nNo hay canciones para reproducir.\n";
        return;
    }

    Cancion* actual = cabeza;
    int tecla;

    cout << "\n--- MODO REPRODUCCION ---\n";
    cout << "Flecha derecha  -> siguiente\n";
    cout << "Flecha izquierda -> anterior\n";
    cout << "ESC -> volver al menu\n\n";

    cout << "Reproduciendo: " << actual->nombre
         << " - " << actual->artista
         << " [" << actual->duracion << "]\n";

    while (true) {
        tecla = getch();

        if (tecla == 0 || tecla == 224) {
            tecla = getch();

            if (tecla == 77) {
                actual = actual->siguiente;
                cout << "\nReproduciendo: " << actual->nombre
                     << " - " << actual->artista
                     << " [" << actual->duracion << "]\n";
            } else if (tecla == 75) {
                actual = actual->anterior;
                cout << "\nReproduciendo: " << actual->nombre
                     << " - " << actual->artista
                     << " [" << actual->duracion << "]\n";
            }
        } else if (tecla == 27) {
            cout << "\nVolviendo al menu...\n";
            break;
        }
    }
}

int main() {
    int opcion;

    cout << "=============================\n";
    cout << "   REPRODUCTOR DE MUSICA     \n";
    cout << "=============================\n";

    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Agregar cancion\n";
        cout << "2. Mostrar lista completa\n";
        cout << "3. Reproducir playlist\n";
        cout << "4. Salir\n";
        cout << "Elige una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: agregarCancion(); break;
            case 2: mostrarLista();   break;
            case 3: reproducirPlaylist(); break;
            case 4: cout << "\nHasta luego!\n"; break;
            default: cout << "\nOpcion no valida.\n";
        }

    } while (opcion != 4);

    return 0;
}