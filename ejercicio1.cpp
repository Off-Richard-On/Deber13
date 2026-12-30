#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Incidencia {
    int codigo;
    string descripcion;
    string desarrollador;
    double horasEstimadas;
};

// Matriz de seguridad (variable global)
int tarjeta[3][3] = {
    {47, 82, 15},
    {63, 29, 94},
    {38, 71, 56}
};

bool tarjetaExiste(int codigo) {
    for (int i=0; i<3; i++) {
        for (int j=0; j<3;j++) {
            if (codigo == tarjeta[i][j]) {
                return true;
            }
        }
    }
    return false;
}

bool iniciarSesion() {
    string usuarioDef = "devadmin";
    string claveDef = "bugtrack2026";

    string usuario, clave;
    int codigo;

    int contador = 0;

    do {
        cout<<"Usuario: ";
        cin>>usuario;
        cout<<"Contrasena: ";
        cin>>clave;
        if (usuario != usuarioDef || clave != claveDef) {
            cout<<"Credenciales incorrectas. ";
        }else {
            cout<<"Codigo de seguridad (2 digitos): ";
            cin>>codigo;
            if (tarjetaExiste(codigo)) {
                cout<<"ACCESO CONCEDIDO\n";
                return true;
            }
            cout<<"Codigo incorrecto. ";
        }
        contador++;
        cout<<"Intentos restantes: "<<3-contador<<endl;
        cout<<"\n";
    }while (contador < 3);
    cout<<"ACCESO DENEGADO\n";
    return false;
}

int codigoExiste(const vector<Incidencia>& i, int codigo) {
    for (int j=0; j<i.size(); j++) {
        if (codigo == i[j].codigo) {
            return j;
        }
    }
    return -1;
}

double solicitarHoras() {
    double hora;
    do {
        cout<<"Horas estimadas: ";
        cin>>hora;
        if (hora <= 0) {
            cout<<"\nRango invalido\n";
        }
    }while (hora <= 0);

    return hora;
}

void crearIncidencia(vector<Incidencia>& i) {
    Incidencia n;

    cout<<"\nIngrese el codigo: ";
    cin>>n.codigo;
    if (n.codigo <= 0 || codigoExiste(i, n.codigo) != -1) {
        cout<<"\nRango invalido o incidencia ya existente\n";
        return;
    }
    cin.ignore();
    cout<<"Descripcion: ";
    getline(cin, n.descripcion);
    cout<<"Desarrollador: ";
    getline(cin, n.desarrollador);
    n.horasEstimadas = solicitarHoras();

    i.push_back(n);
    cout<<"\nAgregada exitosamente\n";
}

void mostrarIncidencia(const vector<Incidencia>& i, int pos) {
    cout<<"\nIncidencia "<<pos+1;
    cout<<"\nCodigo: "<<i[pos].codigo;
    cout<<"\nDescripcion: "<<i[pos].descripcion;
    cout<<"\nDesarrollador: "<<i[pos].desarrollador;
    cout<<"\nHoras estimadas: "<<i[pos].horasEstimadas;
    cout<<"\n";
}

void listarIncidencias(const vector<Incidencia>& i) {
    if (i.empty()){cout<<"\nNo hay registros"; return; }

    for (int j=0; j<i.size(); j++) {
        mostrarIncidencia(i, j);
    }
}

void actualizarIncidencia(vector<Incidencia>& i) {
    if (i.empty()){cout<<"\nNo hay registros"; return; }

    int codigo;
    cout<<"\nIngrese el codigo de la incidencia a actualizar: ";
    cin>>codigo;

    int pos = codigoExiste(i, codigo);

    if (pos == -1){cout<<"\nDicha incidencia no existe\n"; return;}

    cin.ignore();
    cout<<"*Actualizando*";
    cout<<"\nDescripcion: ";
    getline(cin, i[pos].descripcion);
    cout<<"Desarrollador: ";
    getline(cin, i[pos].desarrollador);
    i[pos].horasEstimadas = solicitarHoras();

    cout<<"\nActualizada exitosamente\n";
}

void eliminarIncidencia(vector<Incidencia>& i) {
    if (i.empty()){cout<<"\nNo hay registros"; return; }

    int codigo;
    cout<<"\nIngrese el codigo de la incidencia a eliminar: ";
    cin>>codigo;

    int pos = codigoExiste(i, codigo);

    if (pos == -1){cout<<"\nDicha incidencia no existe\n"; return;}

    mostrarIncidencia(i, pos);
    char respuesta;
    cout<<"\nConfirma su eliminacion? (S/N): ";
    cin>>respuesta;
    if (respuesta != 'S') {
        cout<<"\nRegresando al menu...";
        return;
    }

    i.erase(i.begin()+pos);
    cout<<"\nEliminada exitosamente\n";
}

void mostrarMenu() {
    cout<<"\nBUGTRACK - MENU PRINCIPAL\n";
    cout<<"1. Crear incidencia\n";
    cout<<"2. Actualizar incidencia\n";
    cout<<"3. Eliminar incidencia\n";
    cout<<"4. Listar incidencias\n";
    cout<<"5. Salir\n";
    cout<<"Opcion: ";
}

int main() {
    vector<Incidencia> incidencias;

    if (iniciarSesion()) {
        int opc;
        do {
            mostrarMenu();
            cin>>opc;
            switch (opc) {
                case 1: crearIncidencia(incidencias); break;
                case 2: actualizarIncidencia(incidencias); break;
                case 3: eliminarIncidencia(incidencias); break;
                case 4: listarIncidencias(incidencias); break;
                case 5: cout<<"\nSaliendo...\n"; break;
                default: cout<<"\nRango invalido\n"; break;
            }
            cout<<"\n";
        }while (opc != 5);
    }

    return 0;
}
