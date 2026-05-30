#include "utilidades.h"
#include <iostream>
#include <fstream>
using namespace std;

void respaldoProductos() {
    ofstream archivo("productos.dat", ios::binary);
    for (auto &p : productos) {
        archivo.write((char*)&p, sizeof(Producto));
    }
    archivo.close();
    cout << "Respaldo realizado.\n";
}

void restaurarProductos() {
    ifstream archivo("productos.dat", ios::binary);
    if (!archivo) {
        cout << "No existe respaldo.\n";
        return;
    }
    productos.clear();
    Producto p;
    while (archivo.read((char*)&p, sizeof(Producto))) {
        productos.push_back(p);
    }
    archivo.close();
    cout << "Productos restaurados.\n";
}
