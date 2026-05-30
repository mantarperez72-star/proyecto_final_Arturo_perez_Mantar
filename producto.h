#ifndef PRODUCTOS_H
#define PRODUCTOS_H
#include <string>
#include <vector>
using namespace std;

struct Producto {
    int codigo;
    string nombre;
    double precio;
    int stock;
    bool activo;
};

extern vector<Producto> productos;

void registrarProducto();
void listarProductos();
Producto* buscarProducto(int codigo);
void modificarProducto();
void desactivarProducto();
void ordenarProductosPorPrecio();
void ordenarProductosPorNombre();
void ordenarProductosPorCodigo();

#endif
