#include <iostream>
#include <vector>
#include <iomanip>
#include "tienda.h"

using namespace std;

int main() {
    vector<Producto> catalogo = {
        Producto(1, 25.00, "Leche", "Lacteos", true),
        Producto(2, 30.00, "Cafe", "Bebidas", true),
        Producto(3, 15.00, "Pan", "Panaderia", true),
        Producto(4, 20.00, "Azucar", "Despensa", true)
    };

    vector<Compra> carrito;
    int opcion = -1;

    cout << fixed << setprecision(2);
    cout << "Bienvenido\n\n";

    while (opcion != 0) {
        for (size_t i = 0; i < catalogo.size(); i++) {
            cout << catalogo[i].ID << ". " << catalogo[i].Nombre 
                 << " ($" << catalogo[i].Precio << ")";
            if (!catalogo[i].Disponible) {
                cout << " [Agotado]";
            }
            cout << "   ";
        }
        cout << "\n0. Comprar\n\n";

        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (opcion >= 1 && opcion <= (int)catalogo.size()) {
            if (!catalogo[opcion - 1].Disponible) {
                cout << "Producto no disponible.\n\n";
                continue;
            }

            int cant;
            cout << opcion << ". " << catalogo[opcion - 1].Nombre << ", ¿Cantidad? ";
            cin >> cant;

            if (cant > 0) {
                bool encontrado = false;
                for (size_t i = 0; i < carrito.size(); i++) {
                    if (carrito[i].producto == opcion) {
                        carrito[i].cantidad += cant;
                        encontrado = true;
                        break;
                    }
                }
                if (!encontrado) {
                    carrito.push_back(Compra(opcion, cant));
                }
            }
            cout << "\n";
        } else if (opcion != 0) {
            cout << "Opcion invalida.\n\n";
        }
    }

    if (carrito.empty()) {
        cout << "\nNo seleccionaste ningun producto. ¡Hasta luego!\n";
        return 0;
    }

    Pago pago;
    float total = calcularTotalCarrito(catalogo, carrito);

    cout << "\nTotal a pagar: $" << total << "\n";
    cout << "0. ¿Con que billete paga? ";
    cin >> pago.billete;

    while (pago.billete < total) {
        cout << "Monto insuficiente (Total: $" << total << "). Ingrese un billete mayor: ";
        cin >> pago.billete;
    }

    pago.calcularCambio(total);

    cout << "\n========================================\n";
    cout << "            TICKET DE COMPRA            \n";
    cout << "========================================\n";
    cout << left << setw(6) << "CANT" 
         << setw(14) << "PRODUCTO" 
         << setw(10) << "P. UNIT" 
         << "SUBTOTAL\n";
    cout << "----------------------------------------\n";

    for (size_t i = 0; i < carrito.size(); i++) {
        int idProd = carrito[i].producto;
        double precioUnit = catalogo[idProd - 1].Precio;
        double subtotal = precioUnit * carrito[i].cantidad;

        cout << left << setw(6) << carrito[i].cantidad
             << setw(14) << catalogo[idProd - 1].Nombre
             << "$" << setw(9) << precioUnit
             << "$" << subtotal << "\n";
    }

    cout << "----------------------------------------\n";
    cout << right << setw(30) << "TOTAL: $" << total << "\n";
    cout << right << setw(30) << "PAGO CON: $" << pago.billete << "\n";
    cout << right << setw(30) << "CAMBIO: $" << pago.cambio << "\n";
    cout << "========================================\n";
    cout << "         ¡GRACIAS POR SU COMPRA!        \n";
    cout << "========================================\n";

    return 0;
}