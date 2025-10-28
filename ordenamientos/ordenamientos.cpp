#include <iostream>
#include <string>
using namespace std;

struct Solicitud {
    string nombre;
    string carrera;
    string preparatoria;
    float promedio;
};
//ordenamiento por insercion
void insercion(Solicitud arr[], int ultind) {
    int i = 1;
    while (i <= ultind) {
        Solicitud aux = arr[i];
        int j = i;
        while (j > 0 && aux.promedio > arr[j - 1].promedio) { // orden descendente
            arr[j] = arr[j - 1];
            j = j - 1;
        }
        if (i != j)
            arr[j] = aux;
        i = i + 1;
    }
}

//busqueda binaria
int busquedaBinaria(float elem, Solicitud arr[], int ultind) {
    int i = 0;
    int j = ultind;
    while (i <= j) {
        int medio = (i + j) / 2;

        // Igualdad con redondeo sin usar fabs
        if ((int)(arr[medio].promedio * 10 + 0.5) == (int)(elem * 10 + 0.5))
            return medio;

        // OJO: arreglo DESCENDENTE (mayores a la izquierda)
        if (elem < arr[medio].promedio) {
            // elem es menor: buscar a la DERECHA
            i = medio + 1;
        } else {
            // elem es mayor: buscar a la IZQUIERDA
            j = medio - 1;
        }
    }
    return -1;
}




int main() {
    Solicitud lista[100];
    int total = -1;
    int opcion;

    do {
        cout << "\n MENU \n";
        cout << "1. Dar de alta solicitud\n";
        cout << "2. Buscar solicitud por promedio\n";
        cout << "3. Mostrar todas las solicitudes\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
        case 1:
            total++;
            cout << "\nNombre del alumno: ";
            getline(cin, lista[total].nombre);
            cout << "Carrera: ";
            getline(cin, lista[total].carrera);
            cout << "Preparatoria: ";
            getline(cin, lista[total].preparatoria);
            cout << "Promedio general: ";
            cin >> lista[total].promedio;

            insercion(lista, total);
            cout << "Solicitud registrada correctamente.\n";
            break;

        case 2:
            if (total < 0) {
                cout << "No hay solicitudes registradas.\n";
                break;
            }

            float prom;
            cout << "Ingrese promedio a buscar: ";
            cin >> prom;

            int pos;
            pos = busquedaBinaria(prom, lista, total);
            if (pos == -1) {
                cout << "Solicitud no encontrada. Debe darla de alta.\n";
            } else {
                cout << "\nSolicitud encontrada en lugar #" << pos + 1 << ":\n";
                cout << "Nombre: " << lista[pos].nombre << endl;
                cout << "Carrera: " << lista[pos].carrera << endl;
                cout << "Preparatoria: " << lista[pos].preparatoria << endl;
                cout << "Promedio: " << lista[pos].promedio << endl;
            }
            break;

        case 3:
            if (total < 0) {
                cout << "No hay solicitudes registradas.\n";
            } else {
                cout << "\nLISTA DE SOLICITUDES - ORDENADAS POR PROMEDIO\n";
                for (int k = 0; k <= total; k++) {
                    cout << k + 1 << ". " << lista[k].nombre
                         << " | Promedio: " << lista[k].promedio << endl;
                }
            }
            break;

        case 0:
            cout << "\nSaliendo del programa...\n";
            break;

        default:
            cout << "Opcion no valida.\n";
            break;
        }
    } while (opcion != 0);

    return 0;
}
