#include <iostream>
#include <iomanip>
#include <limits>
#include <chrono>

using namespace std;
using namespace chrono;

// ==================== PROTOTIPOS DE FUNCIONES ====================

// Funciones principales
unsigned long long factorialRecursivo(int n);
unsigned long long factorialIterativo(int n);

// Funciones auxiliares
void mostrarMenu();
void limpiarPantalla();
void pausar();
int validarEntrada();
void ejecutarFactorialRecursivo();
void ejecutarFactorialIterativo();
void compararImplementaciones();
void mostrarEncabezado(const string& titulo);

// ==================== FUNCIÓN PRINCIPAL ====================

int main() {
    int opcion;
    bool continuar = true;

    while (continuar) {
        limpiarPantalla();
        mostrarMenu();
        
        cout << "\n>> Ingrese su opcion: ";
        opcion = validarEntrada();

        switch (opcion) {
            case 1:
                ejecutarFactorialRecursivo();
                break;
            case 2:
                ejecutarFactorialIterativo();
                break;
            case 3:
                compararImplementaciones();
                break;
            case 4:
                cout << "\n¡Gracias por usar el programa!" << endl;
                cout << "Equipo #3 - Universidad de Oriente UNIVO" << endl;
                continuar = false;
                break;
            default:
                cout << "\n[ERROR] Opcion invalida. Intente nuevamente." << endl;
                pausar();
        }
    }

    return 0;
}

// ==================== IMPLEMENTACIONES DE FACTORIAL ====================

/**
 * Calcula el factorial de un número usando recursividad
 * @param n: número entero no negativo
 * @return: factorial de n
 */
unsigned long long factorialRecursivo(int n) {
    // Caso base: 0! = 1 y 1! = 1
    if (n == 0 || n == 1) {
        return 1;
    }
    
    // Caso recursivo: n! = n * (n-1)!
    return n * factorialRecursivo(n - 1);
}

/**
 * Calcula el factorial de un número usando iteración
 * @param n: número entero no negativo
 * @return: factorial de n
 */
unsigned long long factorialIterativo(int n) {
    unsigned long long resultado = 1;
    
    // Multiplica todos los números desde 2 hasta n
    for (int i = 2; i <= n; i++) {
        resultado *= i;
    }
    
    return resultado;
}

// ==================== FUNCIONES DE EJECUCIÓN ====================

void ejecutarFactorialRecursivo() {
    limpiarPantalla();
    mostrarEncabezado("FACTORIAL RECURSIVO");
    
    cout << "\nIngrese un numero entero no negativo: ";
    int numero = validarEntrada();
    
    // Validar que el número sea no negativo
    if (numero < 0) {
        cout << "\n[ERROR] El factorial no esta definido para numeros negativos." << endl;
        pausar();
        return;
    }
    
    // Validar límite para evitar overflow (20! es el máximo para unsigned long long)
    if (numero > 20) {
        cout << "\n[ADVERTENCIA] El numero es demasiado grande (maximo: 20)" << endl;
        cout << "El resultado podria causar desbordamiento." << endl;
        pausar();
        return;
    }
    
    // Medir tiempo de ejecución
    auto inicio = high_resolution_clock::now();
    unsigned long long resultado = factorialRecursivo(numero);
    auto fin = high_resolution_clock::now();
    auto duracion = duration_cast<microseconds>(fin - inicio);
    
    // Mostrar resultados
    cout << "\n=====================================" << endl;
    cout << "RESULTADO (Metodo Recursivo)" << endl;
    cout << "=====================================" << endl;
    cout << numero << "! = " << resultado << endl;
    cout << "Tiempo de ejecucion: " << duracion.count() << " microsegundos" << endl;
    cout << "=====================================" << endl;
    
    pausar();
}

void ejecutarFactorialIterativo() {
    limpiarPantalla();
    mostrarEncabezado("FACTORIAL ITERATIVO");
    
    cout << "\nIngrese un numero entero no negativo: ";
    int numero = validarEntrada();
    
    // Validar que el número sea no negativo
    if (numero < 0) {
        cout << "\n[ERROR] El factorial no esta definido para numeros negativos." << endl;
        pausar();
        return;
    }
    
    // Validar límite para evitar overflow
    if (numero > 20) {
        cout << "\n[ADVERTENCIA] El numero es demasiado grande (maximo: 20)" << endl;
        cout << "El resultado podria causar desbordamiento." << endl;
        pausar();
        return;
    }
    
    // Medir tiempo de ejecución
    auto inicio = high_resolution_clock::now();
    unsigned long long resultado = factorialIterativo(numero);
    auto fin = high_resolution_clock::now();
    auto duracion = duration_cast<microseconds>(fin - inicio);
    
    // Mostrar resultados
    cout << "\n=====================================" << endl;
    cout << "RESULTADO (Metodo Iterativo)" << endl;
    cout << "=====================================" << endl;
    cout << numero << "! = " << resultado << endl;
    cout << "Tiempo de ejecucion: " << duracion.count() << " microsegundos" << endl;
    cout << "=====================================" << endl;
    
    pausar();
}

void compararImplementaciones() {
    limpiarPantalla();
    mostrarEncabezado("COMPARACION: RECURSIVO VS ITERATIVO");
    
    cout << "\nIngrese un numero entero no negativo: ";
    int numero = validarEntrada();
    
    // Validaciones
    if (numero < 0) {
        cout << "\n[ERROR] El factorial no esta definido para numeros negativos." << endl;
        pausar();
        return;
    }
    
    if (numero > 20) {
        cout << "\n[ADVERTENCIA] El numero es demasiado grande (maximo: 20)" << endl;
        pausar();
        return;
    }
    
    // Ejecutar versión recursiva
    auto inicioRec = high_resolution_clock::now();
    unsigned long long resultadoRec = factorialRecursivo(numero);
    auto finRec = high_resolution_clock::now();
    auto duracionRec = duration_cast<microseconds>(finRec - inicioRec);
    
    // Ejecutar versión iterativa
    auto inicioIter = high_resolution_clock::now();
    unsigned long long resultadoIter = factorialIterativo(numero);
    auto finIter = high_resolution_clock::now();
    auto duracionIter = duration_cast<microseconds>(finIter - inicioIter);
    
    // Mostrar comparación
    cout << "\n========================================" << endl;
    cout << "        COMPARACION DE RESULTADOS       " << endl;
    cout << "========================================" << endl;
    cout << "Numero: " << numero << endl;
    cout << "----------------------------------------" << endl;
    cout << "RECURSIVO:" << endl;
    cout << "  Resultado: " << resultadoRec << endl;
    cout << "  Tiempo:    " << duracionRec.count() << " microsegundos" << endl;
    cout << "----------------------------------------" << endl;
    cout << "ITERATIVO:" << endl;
    cout << "  Resultado: " << resultadoIter << endl;
    cout << "  Tiempo:    " << duracionIter.count() << " microsegundos" << endl;
    cout << "----------------------------------------" << endl;
    
    // Análisis de eficiencia
    if (duracionIter.count() < duracionRec.count()) {
        double diferencia = (double)duracionRec.count() / duracionIter.count();
        cout << "CONCLUSION: El metodo iterativo fue " << fixed << setprecision(2) 
             << diferencia << "x mas rapido" << endl;
    } else if (duracionRec.count() < duracionIter.count()) {
        double diferencia = (double)duracionIter.count() / duracionRec.count();
        cout << "CONCLUSION: El metodo recursivo fue " << fixed << setprecision(2) 
             << diferencia << "x mas rapido" << endl;
    } else {
        cout << "CONCLUSION: Ambos metodos tardaron el mismo tiempo" << endl;
    }
    cout << "========================================" << endl;
    
    pausar();
}

// ==================== FUNCIONES AUXILIARES ====================

void mostrarMenu() {
    cout << "========================================" << endl;
    cout << "   PROYECTO FINAL - ESTRUCTURA DE DATOS" << endl;
    cout << "        ALGORITMO: FACTORIAL           " << endl;
    cout << "========================================" << endl;
    cout << "        Universidad de Oriente UNIVO   " << endl;
    cout << "              EQUIPO #3                " << endl;
    cout << "========================================" << endl;
    cout << "\n1. Factorial (Metodo Recursivo)" << endl;
    cout << "2. Factorial (Metodo Iterativo)" << endl;
    cout << "3. Comparar ambas implementaciones" << endl;
    cout << "4. Salir" << endl;
    cout << "========================================" << endl;
}

void mostrarEncabezado(const string& titulo) {
    cout << "========================================" << endl;
    cout << "  " << titulo << endl;
    cout << "========================================" << endl;
}

void limpiarPantalla() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pausar() {
    cout << "\nPresione ENTER para continuar...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

int validarEntrada() {
    int valor;
    
    while (!(cin >> valor)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[ERROR] Entrada invalida. Ingrese un numero entero: ";
    }
    
    return valor;
}
