#ifndef VENTAS_H
#define VENTAS_H
#include "producto.h"

struct Venta {
    int codigoProducto;
    int cantidad;
    double subtotal;
    double total;
    int mes;
};

void crearVenta();
void mostrarVentasMensuales();

#endif
