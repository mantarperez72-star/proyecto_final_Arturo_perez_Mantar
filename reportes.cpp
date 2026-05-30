#include "reportes.h"
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

void reporteVentas() {
    ifstream archivo("ventas.dat", ios::binary);
    if (!archivo) {
        cout << "No hay ventas registradas.\n";
        return;
    }
    Venta v;
    cout << "\n--- Reporte de Ventas ---\n";
    cout << setw(10) << "Codigo" << setw(10) << "Cant"
         << setw(10) << "Subtotal" << setw(10) << "Total"
         << setw(10) << "Mes" << endl;
    while (archivo.read((char*)&v, sizeof(Venta))) {
        cout << setw(10) << v.codigoProducto
             << setw(10) << v.cantidad
             << setw(10) << fixed << setprecision(2) << v.subtotal
             << setw(10) << v.total
             << setw(10) << v.mes << endl;
    }
    archivo.close();
}

void exportarVentasTXT() {
    ifstream archivo("ventas.dat", ios::binary);
    ofstream salida("reporte_ventas.txt");
    Venta v;
    while (archivo.read((char*)&v, sizeof(Venta))) {
        salida << v.codigoProducto << "," << v.cantidad << ","
               << v.subtotal << "," << v.total << "," << v.mes << "\n";
    }
    archivo.close();
    salida.close();
    cout << "Reporte exportado a reporte_ventas.txt\n";
}
