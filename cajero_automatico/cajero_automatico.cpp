#include <iostream>
#include <string>
#include <limits> // Para limpiar el buffer de entrada

using namespace std;

// REQUISITO: Uso de estructuras para representar cuentas
struct Cuenta {
    int id;
    int nip;
    string nombre;
    double saldo;
};

// Prototipos de funciones
void mostrarMenu();
Cuenta* autenticarUsuario(Cuenta cuentas[], int tamano, int id, int nip);
Cuenta* buscarCuenta(Cuenta cuentas[], int tamano, int idDestino);
void consultarSaldo(Cuenta* cuenta);
void depositar(Cuenta* cuenta);
void retirar(Cuenta* cuenta);
void transferir(Cuenta* origen, Cuenta cuentas[], int tamano);
void limpiarBuffer();

int main() {
    // REQUISITO: Arreglos y Mínimo 3 cuentas simuladas
    const int NUM_CUENTAS = 3;
    Cuenta cuentas[NUM_CUENTAS] = {
        {1001, 1234, "Juan Perez", 5000.00},
        {1002, 5678, "Maria Lopez", 15000.50},
        {1003, 4321, "Carlos Ruiz", 300.00}
    };

    int idIngresado, nipIngresado;
    Cuenta* cuentaActual = nullptr; // REQUISITO: Punteros

    cout << "--- BIENVENIDO AL SISTEMA DE CAJERO AUTOMATICO ---" << endl;

    // Login simple
    bool autenticado = false;
    while (!autenticado) {
        cout << "\nIngrese su No. de Cuenta: ";
        if (!(cin >> idIngresado)) { // Validación básica de tipo de dato
            cout << "Error: Entrada no numerica." << endl;
            limpiarBuffer();
            continue;
        }
        cout << "Ingrese su NIP: ";
        if (!(cin >> nipIngresado)) {
            cout << "Error: Entrada no numerica." << endl;
            limpiarBuffer();
            continue;
        }

        // Llamada a función que retorna puntero
        cuentaActual = autenticarUsuario(cuentas, NUM_CUENTAS, idIngresado, nipIngresado);

        if (cuentaActual != nullptr) {
            autenticado = true;
            cout << "\nBienvenido, " << cuentaActual->nombre << endl;
        }
        else {
            cout << "Credenciales incorrectas. Intente nuevamente." << endl;
        }
    }

    // REQUISITO: Control de flujo (Repetición y Selección)
    int opcion = 0;
    do {
        mostrarMenu();
        if (!(cin >> opcion)) {
            cout << "Entrada invalida. Por favor ingrese un numero." << endl;
            limpiarBuffer();
            continue;
        }

        // REQUISITO: Manejo de excepciones
        try {
            switch (opcion) {
            case 1:
                consultarSaldo(cuentaActual);
                break;
            case 2:
                depositar(cuentaActual);
                break;
            case 3:
                retirar(cuentaActual);
                break;
            case 4:
                transferir(cuentaActual, cuentas, NUM_CUENTAS);
                break;
            case 5:
                cout << "Saliendo del sistema. Gracias por su preferencia." << endl;
                break;
            default:
                cout << "Opcion no valida. Intente de nuevo." << endl;
            }
        }
        catch (const char* msg) {
            // Captura de excepciones lanzadas en las funciones
            cerr << "\n>>> ERROR DE OPERACION: " << msg << " <<<" << endl;
        }
        catch (...) {
            cerr << "\n>>> ERROR DESCONOCIDO OCURRIO <<<" << endl;
        }

    } while (opcion != 5);

    return 0;
}

// Implementación de Funciones

void mostrarMenu() {
    cout << "\n--- MENU PRINCIPAL ---" << endl;
    cout << "1. Consultar Saldo" << endl;
    cout << "2. Depositar" << endl;
    cout << "3. Retirar" << endl;
    cout << "4. Transferir Fondos" << endl;
    cout << "5. Salir" << endl;
    cout << "Seleccione una opcion: ";
}

// Retorna un puntero a la cuenta encontrada o nullptr si no existe
Cuenta* autenticarUsuario(Cuenta cuentas[], int tamano, int id, int nip) {
    for (int i = 0; i < tamano; i++) {
        if (cuentas[i].id == id && cuentas[i].nip == nip) {
            return &cuentas[i]; // Retorna la dirección de memoria de la cuenta
        }
    }
    return nullptr;
}

Cuenta* buscarCuenta(Cuenta cuentas[], int tamano, int idDestino) {
    for (int i = 0; i < tamano; i++) {
        if (cuentas[i].id == idDestino) {
            return &cuentas[i];
        }
    }
    return nullptr;
}

void consultarSaldo(Cuenta* cuenta) {
    // Uso del operador flecha (->) para acceder a miembros desde un puntero
    cout << "\nSu saldo actual es: $" << cuenta->saldo << endl;
}

void depositar(Cuenta* cuenta) {
    double monto;
    cout << "Ingrese monto a depositar: $";
    cin >> monto;

    if (cin.fail() || monto <= 0) {
        limpiarBuffer();
        throw "El monto debe ser un numero positivo."; // Lanzar excepción
    }

    cuenta->saldo += monto;
    cout << "Deposito exitoso. Nuevo saldo: $" << cuenta->saldo << endl;
}

void retirar(Cuenta* cuenta) {
    double monto;
    cout << "Ingrese monto a retirar: $";
    cin >> monto;

    if (cin.fail() || monto <= 0) {
        limpiarBuffer();
        throw "El monto debe ser un numero positivo.";
    }

    if (monto > cuenta->saldo) {
        throw "Fondos insuficientes para realizar el retiro.";
    }

    cuenta->saldo -= monto;
    cout << "Retiro exitoso. Nuevo saldo: $" << cuenta->saldo << endl;
}

void transferir(Cuenta* origen, Cuenta cuentas[], int tamano) {
    int idDestino;
    double monto;

    cout << "Ingrese el ID de la cuenta destino: ";
    cin >> idDestino;

    if (origen->id == idDestino) {
        throw "No puede transferir dinero a su misma cuenta.";
    }

    Cuenta* destino = buscarCuenta(cuentas, tamano, idDestino);

    if (destino == nullptr) {
        throw "Cuenta destino no encontrada.";
    }

    cout << "Cuenta encontrada: " << destino->nombre << endl;
    cout << "Ingrese monto a transferir: $";
    cin >> monto;

    if (cin.fail() || monto <= 0) {
        limpiarBuffer();
        throw "Monto invalido.";
    }

    if (monto > origen->saldo) {
        throw "Fondos insuficientes para la transferencia.";
    }

    // Operación transaccional
    origen->saldo -= monto;
    destino->saldo += monto;

    cout << "Transferencia exitosa a " << destino->nombre << "." << endl;
    cout << "Su nuevo saldo es: $" << origen->saldo << endl;
}

void limpiarBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}