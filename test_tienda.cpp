#include <iostream>
#include <cassert>
#include <cmath>
#include "tienda.h"

using namespace std;

// Función auxiliar para comparar números decimales (float/double) con margen de precisión
bool sonIguales(float a, float b, float epsilon = 0.01f) {
    return fabs(a - b) < epsilon;
}

void testCreacionProducto() {
    Producto p(1, 25.50, "Leche", "Lacteos", true);
    assert(p.ID == 1);
    assert(sonIguales(p.Precio, 25.50f));
    assert(p.Nombre == "Leche");
    assert(p.Categoria == "Lacteos");
    assert(p.Disponible == true);
    cout << "[OK] Test Creacion Producto\n";
}

void testCalculoTotalCarrito() {
    vector<Producto> catalogo = {
        Producto(1, 25.00, "Leche", "Lacteos", true),
        Producto(2, 30.00, "Cafe", "Bebidas", true)
    };

    // 2 Leches ($50) + 1 Cafe ($30) = $80
    vector<Compra> carrito = {
        Compra(1, 2),
        Compra(2, 1)
    };

    float total = calcularTotalCarrito(catalogo, carrito);
    assert(sonIguales(total, 80.00f));
    cout << "[OK] Test Calculo Total Carrito\n";
}

void testCalculoCambioPago() {
    Pago pago;
    pago.billete = 100.00f;
    pago.calcularCambio(80.00f);

    assert(sonIguales(pago.cambio, 20.00f));
    cout << "[OK] Test Calculo Cambio Pago\n";
}

int main() {
    cout << "Ejecutando pruebas unitarias...\n";
    testCreacionProducto();
    testCalculoTotalCarrito();
    testCalculoCambioPago();
    cout << "Todas las pruebas pasaron exitosamente.\n";
    return 0;
}