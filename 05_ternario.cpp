#include <iostream>

using namespace std;

int main()
{
    bool vinoDesayunado;

    cout << "¿Vino desayunado? (1 para Si / 0 para No): ";
    cin >> vinoDesayunado;

    if (vinoDesayunado != 0 && vinoDesayunado != 1) {
        cout << "¡Alerta! Opcion no valida para booleano. Se ajustara a Falso (0)." << endl;
        vinoDesayunado = false;
    }

    cout << "Vino desayunado: " << (vinoDesayunado ? "Sí" : "No") << endl;
    
    return 0;
}