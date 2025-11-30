#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Estructura para representar una cuenta bancaria
// Usamos esto para agrupar los datos relacionados a un usuario
struct Cuenta {
    int numeroCuenta;
    int pin;
    double saldo;
    string nombreTitular;
};

// Variables globales para simular la base de datos del banco
vector<Cuenta> cuentas;

// Prototipos de funciones para mantener el orden
void inicializarDatos();
int autenticarUsuario();
void mostrarMenu();
void consultarSaldo(int indiceUsuario);
void retirarEfectivo(int indiceUsuario);
void depositarEfectivo(int indiceUsuario);
void transferirFondos(int indiceUsuario);
int buscarCuentaPorNumero(int numeroCuenta);

int main() {
    // Cargamos datos ficticios
    inicializarDatos();

    int indiceUsuarioActual = -1;
    bool sesionActiva = true;

    cout << "--- SISTEMA DE CAJERO AUTOMATICO ---" << endl;

    // Loop principal del sistema (Login)
    while (sesionActiva) {
        if (indiceUsuarioActual == -1) {
            indiceUsuarioActual = autenticarUsuario();
        }
        else {
            // Si el usuario esta autenticado, mostramos el menu de operaciones
            int opcion;
            mostrarMenu();
            cin >> opcion;

            switch (opcion) {
            case 1:
                consultarSaldo(indiceUsuarioActual);
                break;
            case 2:
                retirarEfectivo(indiceUsuarioActual);
                break;
            case 3:
                depositarEfectivo(indiceUsuarioActual);
                break;
            case 4:
                transferirFondos(indiceUsuarioActual);
                break;
            case 5:
                cout << "Cerrando sesion..." << endl;
                indiceUsuarioActual = -1; // Resetear usuario
                break;
            case 6:
                cout << "Apagando sistema. Hasta luego." << endl;
                sesionActiva = false;
                break;
            default:
                cout << "Opcion no valida. Intente de nuevo." << endl;
            }
            cout << endl; // Salto de linea para estetica
        }
    }

    return 0;
}

// Funcion para cargar cuentas predeterminadas
void inicializarDatos() {
    // Cuenta 1
    cuentas.push_back({ 1001, 1234, 5000.00, "Juan Perez" });
    // Cuenta 2
    cuentas.push_back({ 1002, 5678, 300.50, "Maria Lopez" });
    // Cuenta 3
    cuentas.push_back({ 1003, 0000, 15000.00, "Admin Sistema" });
}

// Funcion de Login: retorna el indice del vector donde esta el usuario
// Retorna -1 si falla
int autenticarUsuario() {
    int cuentaIngresada, pinIngresado;

    cout << "\n=== INICIO DE SESION ===" << endl;
    cout << "Ingrese su numero de cuenta: ";
    cin >> cuentaIngresada;
    cout << "Ingrese su PIN: ";
    cin >> pinIngresado;

    // Busqueda lineal para encontrar la cuenta
    for (size_t i = 0; i < cuentas.size(); i++) {
        if (cuentas[i].numeroCuenta == cuentaIngresada && cuentas[i].pin == pinIngresado) {
            cout << "Bienvenido, " << cuentas[i].nombreTitular << "." << endl;
            return i; // Retornamos la posicion en el vector
        }
    }

    cout << "Credenciales incorrectas." << endl;
    return -1;
}

void mostrarMenu() {
    cout << "Seleccione una operacion:" << endl;
    cout << "1. Consultar Saldo" << endl;
    cout << "2. Retirar Efectivo" << endl;
    cout << "3. Depositar Efectivo" << endl;
    cout << "4. Transferir a otra cuenta" << endl;
    cout << "5. Cerrar Sesion" << endl;
    cout << "6. Salir del Sistema" << endl;
    cout << "Opcion: ";
}

void consultarSaldo(int indiceUsuario) {
    cout << "--- CONSULTA DE SALDO ---" << endl;
    cout << "Saldo actual: $" << cuentas[indiceUsuario].saldo << endl;
}

void retirarEfectivo(int indiceUsuario) {
    double cantidad;
    cout << "--- RETIRO DE EFECTIVO ---" << endl;
    cout << "Ingrese cantidad a retirar: ";
    cin >> cantidad;

    // Validaciones basicas
    if (cantidad <= 0) {
        cout << "La cantidad debe ser mayor a cero." << endl;
    }
    else if (cantidad > cuentas[indiceUsuario].saldo) {
        cout << "Fondos insuficientes." << endl;
    }
    else {
        cuentas[indiceUsuario].saldo -= cantidad;
        cout << "Retiro exitoso. Nuevo saldo: $" << cuentas[indiceUsuario].saldo << endl;
    }
}

void depositarEfectivo(int indiceUsuario) {
    double cantidad;
    cout << "--- DEPOSITO ---" << endl;
    cout << "Ingrese cantidad a depositar: ";
    cin >> cantidad;

    if (cantidad <= 0) {
        cout << "La cantidad debe ser positiva." << endl;
    }
    else {
        cuentas[indiceUsuario].saldo += cantidad;
        cout << "Deposito exitoso. Nuevo saldo: $" << cuentas[indiceUsuario].saldo << endl;
    }
}

// Funcion auxiliar para buscar si existe una cuenta destino
int buscarCuentaPorNumero(int numeroCuenta) {
    for (size_t i = 0; i < cuentas.size(); i++) {
        if (cuentas[i].numeroCuenta == numeroCuenta) {
            return i;
        }
    }
    return -1; // No encontrada
}

void transferirFondos(int indiceUsuario) {
    int cuentaDestinoNum;
    double cantidad;

    cout << "--- TRANSFERENCIA ---" << endl;
    cout << "Ingrese el numero de cuenta destino: ";
    cin >> cuentaDestinoNum;

    // Validar que no se transfiera a si mismo
    if (cuentaDestinoNum == cuentas[indiceUsuario].numeroCuenta) {
        cout << "No puede transferirse a si mismo." << endl;
        return;
    }

    int indiceDestino = buscarCuentaPorNumero(cuentaDestinoNum);

    if (indiceDestino != -1) {
        cout << "Cuenta destino: " << cuentas[indiceDestino].nombreTitular << endl;
        cout << "Ingrese monto a transferir: ";
        cin >> cantidad;

        // Validacion de fondos
        if (cantidad > 0 && cantidad <= cuentas[indiceUsuario].saldo) {
            cuentas[indiceUsuario].saldo -= cantidad;   // Restar al origen
            cuentas[indiceDestino].saldo += cantidad;   // Sumar al destino
            cout << "Transferencia exitosa." << endl;
            cout << "Su nuevo saldo es: $" << cuentas[indiceUsuario].saldo << endl;
        }
        else {
            cout << "Fondos insuficientes o cantidad invalida." << endl;
        }
    }
    else {
        cout << "La cuenta destino no existe." << endl;
    }
}