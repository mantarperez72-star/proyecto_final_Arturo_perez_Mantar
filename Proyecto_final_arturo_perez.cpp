#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
using namespace std;


struct Producto {
    int codigo;
    char nombre[30];
    float precio;
    int stock;
    bool activo;
};

struct Venta {
    int idVenta;
    int codigoProducto;
    int cantidad;
    float subtotal;
    float total;
};


void registrarProducto();
void mostrarProductos();
void buscarProductoPorCodigo();
void modificarPrecio();
void actualizarStock();
void eliminarProducto();
void crearVenta();
void menu();


int main() {
    menu();
    return 0;
}


void menu() {
    int opcion;
    do {
        cout << "\n==============================";
        cout << "\n  SISTEMA DE TIENDA";
        cout << "\n==============================";

        cout << "\n1. Registrar producto";
        cout << "\n2. Mostrar productos";
        cout << "\n3. Buscar producto por código";
        cout << "\n4. Modificar precio";
        cout << "\n5. Actualizar stock";
        cout << "\n6. Eliminar producto";
        cout << "\n7. Crear venta";
        cout << "\n8. Salir";
        cout << "\n\nSeleccione una opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1: registrarProducto(); break;
            case 2: mostrarProductos(); break;
            case 3: buscarProductoPorCodigo(); break;
            case 4: modificarPrecio(); break;
            case 5: actualizarStock(); break;
            case 6: eliminarProducto(); break;
            case 7: crearVenta(); break;
            case 8: cout << "\nPrograma finalizado.\n"; break;
            default: cout << "\nOpcion invalida.\n";
        }
    } while(opcion != 8);
}


void registrarProducto() {
    Producto p;
    ofstream archivo("productos.dat", ios::binary | ios::app);

    if(!archivo) {
        cout << "\nError al abrir el archivo.\n";
        return;
    }

    cout << "\n========== REGISTRO ==========";
    cout << "\nCódigo: "; cin >> p.codigo;
    cin.ignore();
    cout << "Nombre: "; cin.getline(p.nombre, 30);
    cout << "Precio: "; cin >> p.precio;
    cout << "Stock: "; cin >> p.stock;
    p.activo = true;

    archivo.write((char*)&p, sizeof(p));
    archivo.close();
    cout << "\n✅ Producto registrado correctamente.\n";
}


void mostrarProductos() {
    Producto p;
    ifstream archivo("productos.dat", ios::binary);
    if(!archivo) {
        cout << "\nNo existe informacion almacenada.\n";
        return;
    }

    cout << "\n========== LISTADO ==========\n";
    while(archivo.read((char*)&p, sizeof(p))) {
        if(p.activo) {
            cout << "\n-------------------------";
            cout << "\nCódigo: " << p.codigo;
            cout << "\nNombre: " << p.nombre;
            cout << "\nPrecio: Q" << fixed << setprecision(2) << p.precio;
            cout << "\nStock: " << p.stock;
            cout << "\n-------------------------\n";
        }
    }
    archivo.close();
}


void buscarProductoPorCodigo() {
    int codigo;
    cout << "\nIngrese código a buscar: ";
    cin >> codigo;

    Producto p;
    ifstream archivo("productos.dat", ios::binary);
    bool encontrado = false;

    while(archivo.read((char*)&p, sizeof(p))) {
        if(p.codigo == codigo && p.activo) {
            cout << "\nProducto encontrado:";
            cout << "\nNombre: " << p.nombre;
            cout << "\nPrecio: Q" << p.precio;
            cout << "\nStock: " << p.stock << endl;
            encontrado = true;
            break;
        }
    }
    archivo.close();

    if(!encontrado) cout << "\n❌ Producto no encontrado.\n";
}


void modificarPrecio() {
    int codigo;
    float nuevoPrecio;
    cout << "\nCódigo: "; cin >> codigo;
    cout << "Nuevo precio: "; cin >> nuevoPrecio;

    fstream archivo("productos.dat", ios::binary | ios::in | ios::out);
    Producto p;
    while(archivo.read((char*)&p, sizeof(p))) {
        if(p.codigo == codigo && p.activo) {
            p.precio = nuevoPrecio;
            archivo.seekp(-sizeof(p), ios::cur);
            archivo.write((char*)&p, sizeof(p));
            cout << "\n✅ Precio actualizado.\n";
            break;
        }
    }
    archivo.close();
}


void actualizarStock() {
    int codigo, nuevoStock;
    cout << "\nCódigo: "; cin >> codigo;
    cout << "Nuevo stock: "; cin >> nuevoStock;

    fstream archivo("productos.dat", ios::binary | ios::in | ios::out);
    Producto p;
    while(archivo.read((char*)&p, sizeof(p))) {
        if(p.codigo == codigo && p.activo) {
            p.stock = nuevoStock;
            archivo.seekp(-sizeof(p), ios::cur);
            archivo.write((char*)&p, sizeof(p));
            cout << "\n✅ Stock actualizado.\n";
            break;
        }
    }
    archivo.close();
}


void eliminarProducto() {
    int codigo;
    cout << "\nCódigo: "; cin >> codigo;

    fstream archivo("productos.dat", ios::binary | ios::in | ios::out);
    Producto p;
    while(archivo.read((char*)&p, sizeof(p))) {
        if(p.codigo == codigo) {
            p.activo = false;
            archivo.seekp(-sizeof(p), ios::cur);
            archivo.write((char*)&p, sizeof(p));
            cout << "\n✅ Producto desactivado.\n";
            break;
        }
    }
    archivo.close();
}


void crearVenta() {
    Venta v;
    cout << "\nID Venta: "; cin >> v.idVenta;
    cout << "Código producto: "; cin >> v.codigoProducto;
    cout << "Cantidad: "; cin >> v.cantidad;

    Producto p;
    fstream archivo("productos.dat", ios::binary | ios::in | ios::out);
    bool encontrado = false;

    while(archivo.read((char*)&p, sizeof(p))) {
        if(p.codigo == v.codigoProducto && p.activo) {
            if(v.cantidad <= p.stock) {
                v.subtotal = p.precio * v.cantidad;

                
                if(v.subtotal > 500) v.subtotal *= 0.95;
                if(v.cantidad % 5 == 0) v.subtotal *= 0.95;

                v.total = v.subtotal * 1.12; // IVA

                
                p.stock -= v.cantidad;
                archivo.seekp(-sizeof(p), ios::cur);
                archivo.write((char*)&p, sizeof(p));

                cout << "\nSubtotal: Q" << fixed << setprecision(2) << v.subtotal;
                cout << "\nTotal (IVA incluido): Q" << v.total << endl;

                ofstream ventas("ventas.dat", ios::binary | ios::app);
                ventas.write((char*)&v, sizeof(v));
                ventas.close();

                cout << "\n Venta registrada.\n";
            } else {
                cout << "\n Stock insuficiente.\n";
            }
            encontrado = true;
            break;
        }
    }
    archivo.close();

    if(!encontrado) cout << "\n Producto no encontrado.\n";
}
