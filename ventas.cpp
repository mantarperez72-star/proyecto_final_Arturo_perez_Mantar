#include "ventas.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <stdexcept>
using namespace std;

double ventasMensuales[12][100] = {0};

void crearVenta() {
    try {
        int codigo, cantidad, mes;
        cout << "Codigo producto: "; cin >> codigo;
        cout << "Cantidad: "; cin >> cantidad;
        cout << "Mes (1-12): "; cin >> mes;
        if (mes < 1 || mes > 12) throw out_of_range("Mes invalido");

        Producto* p = buscarProducto(codigo);
        if (!p) throw runtime_error("Producto no encontrado");
        if (cantidad > p->stock) throw runtime_error("Stock insuficiente");

        double subtotal = p->precio * cantidad;
        double iva = subtotal * 0.12;
        double total = subtotal + iva;
        p->stock -= cantidad;

        ventasMensuales[mes - 1][codigo % 100] += total;

        ofstream archivo("ventas.dat", ios::binary | ios::app);
        Venta v{codigo, cantidad, subtotal, total, mes};
        archivo.write((char*)&v, sizeof(Venta));
        archivo.close();

        cout << "Venta registrada. Total: Q" << fixed << setprecision(2) << total << endl;
    } catch (exception &e) {
        cout << "Error: " << e.what() << endl;
    }
}

void mostrarVentasMensuales() {
    cout << "\n--- Ventas Mensuales ---\n";
    for (int mes = 0; mes < 12; mes++) {
        double totalMes = 0;
        for (int i = 0; i < 100; i++) {
            totalMes += ventasMensuales[mes][i];
        }
        cout << "Mes " << mes+1 << ": Q" << fixed << setprecision(2) << totalMes << endl;
    }
}
