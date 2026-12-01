// --- LIBRERÍAS ---
#include <iostream>  // Permite la entrada y salida de datos en consola (cout para imprimir, cin para leer)
#include <vector>    // Permite usar arreglos dinámicos (vectores) que crecen o se reducen automáticamente
#include <string>    // Permite declarar y manipular cadenas de texto (variables de tipo string)
#include <iomanip>   // "Input/Output Manipulation": sirve para dar formato visual (decimales, columnas, espacios)

using namespace std;

// 1. Clase Producto
class Producto {
public:
    int ID;
    double Precio;
    string Nombre;
    string Categoria;
    bool Disponible;

    // Constructor: función especial que se ejecuta automáticamente al crear un objeto Producto
    // Sirve para inicializar todos sus atributos en una sola línea
    Producto(int id, double precio, string nombre, string categoria, bool disponible) {
        ID = id;
        Precio = precio;
        Nombre = nombre;
        Categoria = categoria;
        Disponible = disponible;
    }
};

// 2. Clase Compra
class Compra {
public:
    int cantidad;
    int producto;

    // Constructor de Compra
    Compra(int prod, int cant) {
        producto = prod;
        cantidad = cant;
    }
};

// 3. Clase Pago
class Pago {
public:
    float billete;
    float cambio;

    // Constructor por defecto (sin parámetros): inicia los valores en 0 para evitar datos basura
    Pago() {
        billete = 0.0f;
        cambio = 0.0f;
    }

    // Método propio de la clase para calcular el cambio
    void calcularCambio(float total) {
        cambio = billete - total;
    }
};

int main() {
    // Declaración del catálogo usando un vector (funciona como una lista flexible de objetos Producto)
    vector<Producto> catalogo = {
        Producto(1, 25.00, "Leche", "Lacteos", true),
        Producto(2, 30.00, "Cafe", "Bebidas", true),
        Producto(3, 15.00, "Pan", "Panaderia", true),
        Producto(4, 20.00, "Azucar", "Despensa", true)
    };

    // Vector vacío donde iremos guardando lo que el usuario agregue al carrito
    vector<Compra> carrito;
    int opcion = -1;

    // fixed: obliga a mostrar los números decimales de forma normal (sin notación científica)
    // setprecision(2): fija exactamente 2 dígitos después del punto decimal (ej. 25.00)
    cout << fixed << setprecision(2); 
    cout << "Bienvenido\n\n";

    // Bucle principal del menú
    while (opcion != 0) {
        // .size() devuelve la cantidad actual de elementos guardados dentro del vector
        // size_t es un tipo de dato entero sin signo ideal para medir tamaños y recorrer vectores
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
                continue; // Salta el resto del ciclo actual y regresa directo al inicio del while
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
                        break; // Rompe el ciclo for inmediatamente porque ya encontró el producto
                    }
                }
                if (!encontrado) {
                    // .push_back() agrega un nuevo elemento al final del vector, aumentando su tamaño
                    carrito.push_back(Compra(opcion, cant));
                }
            }
            cout << "\n";
        } else if (opcion != 0) {
            cout << "Opcion invalida.\n\n";
        }
    }

    // .empty() devuelve true (verdadero) si el vector no tiene ningún elemento guardado
    if (carrito.empty()) {
        cout << "\nNo seleccionaste ningun producto. ¡Hasta luego!\n";
        return 0;
    }

    Pago pago;
    float total = 0.0f;

    // Calcular el total
    for (size_t i = 0; i < carrito.size(); i++) {
        int idProd = carrito[i].producto;
        total += catalogo[idProd - 1].Precio * carrito[i].cantidad;
    }

    cout << "\nTotal a pagar: $" << total << "\n";
    cout << "0. ¿Con que billete paga? ";
    cin >> pago.billete;

    while (pago.billete < total) {
        cout << "Monto insuficiente (Total: $" << total << "). Ingrese un billete mayor: ";
        cin >> pago.billete;
    }

    pago.calcularCambio(total);

    // Imprimir Ticket de compra desglosado
    cout << "\n========================================\n";
    cout << "            TICKET DE COMPRA            \n";
    cout << "========================================\n";
    
    // left: alinea el texto hacia la izquierda dentro del espacio reservado
    // setw(N) ("set width"): reserva un ancho fijo de N caracteres para crear columnas ordenadas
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
    // right: cambia la alineación hacia la derecha para cuadrar los totales
    cout << right << setw(30) << "TOTAL: $" << total << "\n";
    cout << right << setw(30) << "PAGO CON: $" << pago.billete << "\n";
    cout << right << setw(30) << "CAMBIO: $" << pago.cambio << "\n";
    cout << "========================================\n";
    cout << "         ¡GRACIAS POR SU COMPRA!        \n";
    cout << "========================================\n";

    return 0;
}
