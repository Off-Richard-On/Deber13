#include <iostream>
#include <string>
using namespace std;

void parseo(string linea, string &modulo, int &error) {
    size_t pos = linea.find(":");
    modulo = linea.substr(0, pos);
    linea.erase(0, pos+1);

    error = stoi(linea);
}

void llenarArreglos(const string registros[], string modulos[], int errores[]) {
    for (int i=0; i<3; i++) {
        parseo(registros[i], modulos[i], errores[i]);
    }
}

void mostrarArreglos(const string modulos[], const int errores[] ) {
    cout<<"Modulos: ";
    for (int i=0; i<3; i++) {
        cout<<modulos[i]<<" ";
    }

    cout<<"\nErrores: ";
    for (int i=0; i<3; i++) {
        cout<<errores[i]<<" ";
    }
}

int calcularTotal(const int errores[]) {
    int total = 0;

    for (int i=0; i<3; i++) {
        total += errores[i];
    }
    return total;
}

int main() {
    string registros[3] = {"Login:12", "Facturacion:7", "Reportes:25"};
    string modulos[3];
    int errores[3];

    llenarArreglos(registros, modulos, errores);
    mostrarArreglos(modulos, errores);
    cout<<"\nTotal: "<<calcularTotal(errores)<<endl;

    return 0;
}