#include <iostream>

using namespace std;

int main()
{
    // Declaración de variables sin valor inicial
    int edad = 0;
    float altura = 0;
    double peso = 0;
    char sexo = '';
    bool vinoDesayunado = false;

    // Pedir los valores al usuario usando cin
    cout << "Introduce tu edad: " << endl;
    cin >> edad;

    cout << "Introduce tu altura (ej. 1.75): " << endl;
    cin >> altura;

    cout << "Introduce tu peso (ej. 56.24): " << endl;
    cin >> peso;

    cout << "Introduce tu sexo (H/M): " << endl;
    cin >> sexo;

    cout << "¿Vino desayunado? (1 para verdadero/sí, 0 para falso/no): " << endl;
    cin >> vinoDesayunado;

    // Mostrar los valores en pantalla
    cout << "\n--- Datos ingresados ---" << endl;
    cout << "Edad: " << edad << endl;
    cout << "Altura: " << altura << endl;
    cout << "Peso: " << peso << endl;
    cout << "Sexo: " << sexo << endl;
    cout << "Vino desayunado?: " << vinoDesayunado << endl;
    
    return 0;
}