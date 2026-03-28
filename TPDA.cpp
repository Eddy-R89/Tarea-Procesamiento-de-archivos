#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

// Estructura para archivo binario
struct Alumno {
    int id;
    char nombre[30];
    float nota;
};

// ------------------------------
// 1. Crear archivo alumnos.txt
// ------------------------------
void crearArchivoTexto() {
    ofstream archivo("alumnos.txt");

    archivo << "1 Juan 80\n";
    archivo << "2 Maria 90\n";
    archivo << "3 Pedro 75\n";

    archivo.close();
}

// ------------------------------
// 2. Listar registros
// ------------------------------
void listarArchivoTexto() {
    ifstream archivo("alumnos.txt");

    int id;
    string nombre;
    float nota;

    cout << "\nLista de alumnos:\n";

    while (archivo >> id >> nombre >> nota) {
        cout << id << " " << nombre << " " << nota << endl;
    }

    archivo.close();
}

// ------------------------------
// 3. Buscar por ID
// ------------------------------
void buscarAlumno() {
    ifstream archivo("alumnos.txt");

    int idBuscar, id;
    string nombre;
    float nota;

    cout << "\nIngrese ID a buscar: ";
    cin >> idBuscar;

    bool encontrado = false;

    while (archivo >> id >> nombre >> nota) {
        if (id == idBuscar) {
            cout << "Encontrado: " << nombre << " Nota: " << nota << endl;
            encontrado = true;
            break;
        }
    }

    if (!encontrado) {
        cout << "Alumno no encontrado\n";
    }

    archivo.close();
}

// ------------------------------
// 4. Actualizar con archivo temporal
// ------------------------------
void actualizarNota() {
    ifstream archivo("alumnos.txt");
    ofstream temp("temp.txt");

    int idBuscar, id;
    string nombre;
    float nota;

    cout << "\nIngrese ID a actualizar: ";
    cin >> idBuscar;

    while (archivo >> id >> nombre >> nota) {
        if (id == idBuscar) {
            cout << "Nueva nota: ";
            cin >> nota;
        }
        temp << id << " " << nombre << " " << nota << endl;
    }

    archivo.close();
    temp.close();

    remove("alumnos.txt");
    rename("temp.txt", "alumnos.txt");

    cout << "Nota actualizada correctamente\n";
}

// ------------------------------
// 5. Crear archivo binario
// ------------------------------
void crearArchivoBinario() {
    ofstream archivo("alumnos.dat", ios::binary);

    Alumno a;

    a.id = 1; strcpy(a.nombre, "Juan"); a.nota = 80;
    archivo.write((char*)&a, sizeof(a));

    a.id = 2; strcpy(a.nombre, "Maria"); a.nota = 90;
    archivo.write((char*)&a, sizeof(a));

    a.id = 3; strcpy(a.nombre, "Pedro"); a.nota = 75;
    archivo.write((char*)&a, sizeof(a));

    archivo.close();
}

// ------------------------------
// 6. Acceso aleatorio (leer uno)
// ------------------------------
void leerRegistro() {
    ifstream archivo("alumnos.dat", ios::binary);

    int pos;
    cout << "\nIngrese posicion (0,1,2...): ";
    cin >> pos;

    Alumno a;

    archivo.seekg(pos * sizeof(Alumno), ios::beg);
    archivo.read((char*)&a, sizeof(a));

    if (archivo.good()) {
        cout << "ID: " << a.id << " Nombre: " << a.nombre << " Nota: " << a.nota << endl;
    }
    else {
        cout << "Posicion invalida\n";
    }

    archivo.close();
}

// ------------------------------
// 7. Recorrer archivo binario
// ------------------------------
void listarBinario() {
    ifstream archivo("alumnos.dat", ios::binary);

    Alumno a;

    cout << "\nRegistros en archivo binario:\n";

    while (archivo.read((char*)&a, sizeof(a))) {
        cout << a.id << " " << a.nombre << " " << a.nota << endl;
    }

    archivo.close();
}

// ------------------------------
// MAIN
// ------------------------------
int main() {
    int opcion;

    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Crear archivo texto\n";
        cout << "2. Listar alumnos\n";
        cout << "3. Buscar alumno\n";
        cout << "4. Actualizar nota\n";
        cout << "5. Crear archivo binario\n";
        cout << "6. Leer registro binario\n";
        cout << "7. Listar archivo binario\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
        case 1: crearArchivoTexto(); break;
        case 2: listarArchivoTexto(); break;
        case 3: buscarAlumno(); break;
        case 4: actualizarNota(); break;
        case 5: crearArchivoBinario(); break;
        case 6: leerRegistro(); break;
        case 7: listarBinario(); break;
        }

    } while (opcion != 0);

    return 0;
}
