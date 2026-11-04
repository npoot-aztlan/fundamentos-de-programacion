#include <iostream>

using namespace std;

int main()
{
    int edad;
    float altura;
    double peso;
    char sexo;
    bool vinoDesayunado;

    // --- Validación para Edad ---
    cout << "Introduce tu edad (0 a 120): ";
    cin >> edad;

    if (edad < 0 || edad > 120) {
        cout << "¡Alerta! Edad no valida. Se asignara 0 por defecto." << endl;
        edad = 0;
    }

    // --- Validación para Altura ---
    cout << "Introduce tu altura en metros (ej. 1.75): ";
    cin >> altura;
    if (altura <= 0.0 || altura > 2.50) {
        cout << "¡Alerta! Altura no valida. Se asignara 0.0 por defecto." << endl;
        altura = 0.0;
    }

    // --- Validación para Peso ---
    cout << "Introduce tu peso en kg (ej. 56.24): ";
    cin >> peso;
    if (peso <= 0.0 || peso > 300.0) {
        cout << "¡Alerta! Peso no valido. Se asignara 0.0 por defecto." << endl;
        peso = 0.0;
    }

    // --- Validación para Sexo ---
    cout << "Introduce tu sexo (H para Hombre / M para Mujer): ";
    cin >> sexo;
    // Comprobamos si es H, h, M o m
    if (sexo != 'H' && sexo != 'h' && sexo != 'M' && sexo != 'm') {
        cout << "¡Alerta! Opcion de sexo no valida. Se asignara 'Desconocido'." << endl;
        sexo = 'X'; // Usamos 'X' como valor de error/desconocido
    }

    // --- Validación para Booleano (Vino desayunado) ---
    cout << "¿Vino desayunado? (1 para Si / 0 para No): ";
    cin >> vinoDesayunado;
    // Nota: Como 'bool' en C++ acepta numéricamente cualquier entero (convirtiéndolo), 
    // podemos usar un if por si ingresan un número distinto de 0 o 1.
    if (vinoDesayunado != 0 && vinoDesayunado != 1) {
        cout << "¡Alerta! Opcion no valida para booleano. Se ajustara a Falso (0)." << endl;
        vinoDesayunado = false;
    }

    // --- Mostrar los valores en pantalla ---
    cout << "\n===============================" << endl;
    cout << "       DATOS INGRESADOS        " << endl;
    cout << "===============================" << endl;
    cout << "Edad: " << edad << endl;
    cout << "Altura: " << altura << " m" << endl;
    cout << "Peso: " << peso << " kg" << endl;
    cout << "Sexo: " << sexo << endl;
    cout << "Vino desayunado?: " << vinoDesayunado << endl;
    
    return 0;
}