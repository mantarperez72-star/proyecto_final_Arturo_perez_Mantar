#include "producto.h"
#include <iostream>
#include <iomanip>
using namespace std;

vector<Producto> productos;

void registrarProducto() {
    Producto p;
    cout << "Codigo: "; cin >> p.codigo;
    cout << "Nombre: "; cin.ignore(); getline(cin, p.nombre);
    cout << "Precio: "; cin >> p.precio;
    cout << "Stock: "; cin >> p.stock;
    p.activo = true;
    productos.push_back(p);
    cout << "Producto registrado.\n";
}

void listarProductos() {
    cout << "\n--- Lista de Productos ---\n";
    cout << setw(10) << "Codigo" << setw(20) << "Nombre"
         << setw(10) << "Precio" << setw(10) << "Stock" << endl;
    for (auto &p : productos) {
        if (p.activo) {
            cout << setw(10) << p.codigo
                 << setw(20) << p.nombre
                 << setw(10) << fixed << setprecision(2) << p.precio
                 << setw(10) << p.stock << endl;
        }
    }
}

Producto* buscarProducto(int codigo) {
    for (auto &p : productos) {
        if (p.codigo == codigo && p.activo) return &p;
    }
    return nullptr;
}

void modificarProducto() {
    int codigo;
    cout << "Ingrese codigo a modificar: "; cin >> codigo;
    Producto* p = buscarProducto(codigo);
    if (p) {
        cout << "Nuevo precio: "; cin >> p->precio;
        cout << "Nuevo stock: "; cin >> p->stock;
        cout << "Producto actualizado.\n";
    } else {
        cout << "Producto no encontrado.\n";
    }
}

void desactivarProducto() {
    int codigo;
    cout << "Ingrese codigo a desactivar: "; cin >> codigo;
    Producto* p = buscarProducto(codigo);
    if (p) {
        p->activo = false;
        cout << "Producto desactivado.\n";
    } else {
        cout << "Producto no encontrado.\n";
    }
}

void ordenarProductosPorPrecio() {
    for (size_t i = 0; i < productos.size(); i++) {
        for (size_t j = 0; j < productos.size() - 1; j++) {
            if (productos[j].precio > productos[j + 1].precio) {
                swap(productos[j], productos[j + 1]);
            }
        }
    }
    cout << "Productos ordenados por precio.\n";
}
