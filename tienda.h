#ifndef TIENDA_H
#define TIENDA_H

#include <string>
#include <vector>

using namespace std;

class Producto {
public:
    int ID;
    double Precio;
    string Nombre;
    string Categoria;
    bool Disponible;

    Producto(int id, double precio, string nombre, string categoria, bool disponible)
        : ID(id), Precio(precio), Nombre(nombre), Categoria(categoria), Disponible(disponible) {}
};

class Compra {
public:
    int cantidad;
    int producto;

    Compra(int prod, int cant) : producto(prod), cantidad(cant) {}
};

class Pago {
public:
    float billete;
    float cambio;

    Pago() : billete(0.0f), cambio(0.0f) {}

    void calcularCambio(float total) {
        cambio = billete - total;
    }
};

// Función auxiliar para calcular el total del carrito
inline float calcularTotalCarrito(const vector<Producto>& catalogo, const vector<Compra>& carrito) {
    float total = 0.0f;
    for (size_t i = 0; i < carrito.size(); i++) {
        int idProd = carrito[i].producto;
        if (idProd >= 1 && idProd <= (int)catalogo.size()) {
            total += catalogo[idProd - 1].Precio * carrito[i].cantidad;
        }
    }
    return total;
}

#endif