#include <iostream>
#include "producto.h"
#include "ventas.h"
#include "reportes.h"
#include "utilidades.h"
using namespace std;

int main() {
    int opcion;
    do {
        cout << "\n--- MENU PRINCIPAL ---\n";
        cout << "1. Registrar producto\n";
        cout << "2. Listar producto\n";
        cout << "3. Modificar producto\n";
        cout << "4. Desactivar producto\n";
        cout << "5. Ordenar producto por precio\n";
        cout << "6. Crear venta\n";
        cout << "7. Mostrar ventas mensuales\n";
        cout << "8. Reporte de ventas\n";
        cout << "9. Exportar ventas a TXT\n";
        cout << "10. Respaldar producto\n";
        cout << "11. Restaurar producto\n";
        cout << "0. Salir\n";
        cout << "Opcion: "; cin >> opcion;

        switch (opcion) {
            case 1: registrarProducto(); break;
            case 2: listarProductos(); break;
            case 3: modificarProducto(); break;
            case 4: desactivarProducto(); break;
            case 5: ordenarProductosPorPrecio(); break;
            case 6: crearVenta(); break;
            case 7: mostrarVentasMensuales(); break;
            case 8: reporteVentas(); break;
            case 9: exportarVentasTXT(); break;
            case 10: respaldoProductos(); break;
            case 11: restaurarProductos(); break;
        }
    } while (opcion != 0);

    cout << "Saliendo del sistema...\n";
    return 0;
}
