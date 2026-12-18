
#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <windows.h>

using namespace std;

// ==========================================
// ESTRUCTURAS
// ==========================================

struct Product {
    string codigo;
    string nombre;
    string categoria;
    double precio;
    int stock;
};

struct Sale {
    string codigo;
    string codigoProducto;
    string nombreProducto;
    int cantidad;
    double precioUnitario;
    double total;
};

struct Expense {
    string codigo;
    string concepto;
    double monto;
};

// ==========================================
// FUNCIONES DE PRODUCTOS
// ==========================================

bool codigoRepetido(Product* p, int N, string codigo) {
    for (int i = 0; i < N; i++) {
        if (p[i].codigo == codigo) {
            return true;
        }
    }
    return false;
}

Product Ingresar(Product* productos, int N) {
    Product p;

    do {
        cout << "Ingrese el codigo: ";
        cin >> p.codigo;

        if (codigoRepetido(productos, N, p.codigo)) {
            cout << "Error: codigo repetido." << endl;
        }

    } while (codigoRepetido(productos, N, p.codigo));

    cin.ignore();

    cout << "Ingrese el nombre: ";
    getline(cin, p.nombre);

    cout << "Ingrese la categoria: ";
    getline(cin, p.categoria);

    do {
        cout << "Ingrese el precio: ";
        cin >> p.precio;

        if (p.precio <= 0) {
            cout << "El precio debe ser mayor que cero." << endl;
        }

    } while (p.precio <= 0);

    do {
        cout << "Ingrese el stock: ";
        cin >> p.stock;

        if (p.stock < 0) {
            cout << "El stock no puede ser negativo." << endl;
        }

    } while (p.stock < 0);

    return p;
}

void Mostrar(Product p) {
    cout << "Codigo: " << p.codigo << endl;
    cout << "Nombre: " << p.nombre << endl;
    cout << "Categoria: " << p.categoria << endl;
    cout << "Precio: S/ " << fixed << setprecision(2)
         << p.precio << endl;
    cout << "Stock: " << p.stock << endl;
}

void Buscar(Product* p, int N, string codigo) {
    bool encontrado = false;

    for (int i = 0; i < N; i++) {
        if (p[i].codigo == codigo) {
            Mostrar(p[i]);
            encontrado = true;
            break;
        }
    }

    if (!encontrado) {
        cout << "Producto no encontrado." << endl;
    }
}

bool Eliminar(Product* p, int& N, string codigo) {
    for (int i = 0; i < N; i++) {
        if (p[i].codigo == codigo) {

            for (int j = i; j < N - 1; j++) {
                p[j] = p[j + 1];
            }

            N--;
            cout << "Producto eliminado correctamente." << endl;
            return true;
        }
    }

    cout << "Producto no encontrado." << endl;
    return false;
}

bool Modificar(Product* p, int N, string codigo) {
    for (int i = 0; i < N; i++) {
        if (p[i].codigo == codigo) {

            cout << "\nProducto encontrado:" << endl;
            Mostrar(p[i]);

            cin.ignore();

            cout << "\nIngrese el nuevo nombre: ";
            getline(cin, p[i].nombre);

            cout << "Ingrese la nueva categoria: ";
            getline(cin, p[i].categoria);

            do {
                cout << "Ingrese el nuevo precio: ";
                cin >> p[i].precio;
            } while (p[i].precio <= 0);

            do {
                cout << "Ingrese el nuevo stock: ";
                cin >> p[i].stock;
            } while (p[i].stock < 0);

            cout << "Producto modificado correctamente." << endl;
            return true;
        }
    }

    cout << "Producto no encontrado." << endl;
    return false;
}

// ==========================================
// ARCHIVOS DE PRODUCTOS
// ==========================================

bool GuardarTodos(Product* p, int N) {
    ofstream archivo("productos.csv");

    if (!archivo.is_open()) {
        cout << "Error al guardar productos." << endl;
        return false;
    }

    for (int i = 0; i < N; i++) {
        archivo << p[i].codigo << ","
                << p[i].nombre << ","
                << p[i].categoria << ","
                << p[i].precio << ","
                << p[i].stock << endl;
    }

    archivo.close();
    return true;
}

bool GuardarProducto(Product p) {
    ofstream archivo("productos.csv", ios::app);

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo de productos." << endl;
        return false;
    }

    archivo << p.codigo << ","
            << p.nombre << ","
            << p.categoria << ","
            << p.precio << ","
            << p.stock << endl;

    archivo.close();
    return true;
}

void CargarProductos(Product*& p, int& N) {
    ifstream archivo("productos.csv");

    if (!archivo.is_open()) {
        return;
    }

    Product producto;
    string precio, stock;

    while (getline(archivo, producto.codigo, ',') &&
           getline(archivo, producto.nombre, ',') &&
           getline(archivo, producto.categoria, ',') &&
           getline(archivo, precio, ',') &&
           getline(archivo, stock)) {

        producto.precio = stod(precio);
        producto.stock = stoi(stock);

        Product* aux = new Product[N + 1];

        for (int i = 0; i < N; i++) {
            aux[i] = p[i];
        }

        aux[N] = producto;

        delete[] p;
        p = aux;
        N++;
    }

    archivo.close();
}

// ==========================================
// FUNCIONES DE INVENTARIO
// ==========================================

void GestionarInventario(Product* p, int N) {
    if (N == 0) {
        cout << "No hay productos registrados." << endl;
        return;
    }

    string codigo;
    int opcion, cantidad;
    bool encontrado = false;

    cout << "\n1. Entrada de mercaderia" << endl;
    cout << "2. Salida de mercaderia" << endl;
    cout << "Seleccione: ";
    cin >> opcion;

    cout << "Ingrese el codigo del producto: ";
    cin >> codigo;

    for (int i = 0; i < N; i++) {
        if (p[i].codigo == codigo) {

            encontrado = true;

            cout << "\nProducto: " << p[i].nombre << endl;
            cout << "Stock actual: " << p[i].stock << endl;

            do {
                cout << "Ingrese la cantidad: ";
                cin >> cantidad;
            } while (cantidad <= 0);

            if (opcion == 1) {
                p[i].stock += cantidad;
                cout << "Entrada registrada correctamente." << endl;
            }
            else if (opcion == 2) {
                if (cantidad <= p[i].stock) {
                    p[i].stock -= cantidad;
                    cout << "Salida registrada correctamente." << endl;
                }
                else {
                    cout << "No hay suficiente stock." << endl;
                    return;
                }
            }
            else {
                cout << "Opcion invalida." << endl;
                return;
            }

            cout << "Nuevo stock: " << p[i].stock << endl;

            GuardarTodos(p, N);
            break;
        }
    }

    if (!encontrado) {
        cout << "Producto no encontrado." << endl;
    }
}

// ==========================================
// FUNCIONES DE VENTAS
// ==========================================

void CargarVentas(Sale*& v, int& NV) {
    ifstream archivo("ventas.csv");

    if (!archivo.is_open()) {
        return;
    }

    Sale venta;
    string cantidad, precio, total;

    while (getline(archivo, venta.codigo, ',') &&
           getline(archivo, venta.codigoProducto, ',') &&
           getline(archivo, venta.nombreProducto, ',') &&
           getline(archivo, cantidad, ',') &&
           getline(archivo, precio, ',') &&
           getline(archivo, total)) {

        venta.cantidad = stoi(cantidad);
        venta.precioUnitario = stod(precio);
        venta.total = stod(total);

        Sale* aux = new Sale[NV + 1];

        for (int i = 0; i < NV; i++) {
            aux[i] = v[i];
        }

        aux[NV] = venta;

        delete[] v;
        v = aux;
        NV++;
    }

    archivo.close();
}

bool GuardarVenta(Sale v) {
    ofstream archivo("ventas.csv", ios::app);

    if (!archivo.is_open()) {
        cout << "Error al guardar la venta." << endl;
        return false;
    }

    archivo << v.codigo << ","
            << v.codigoProducto << ","
            << v.nombreProducto << ","
            << v.cantidad << ","
            << v.precioUnitario << ","
            << v.total << endl;

    archivo.close();
    return true;
}

void RegistrarVenta(Product* p, int N,
                    Sale*& v, int& NV) {

    if (N == 0) {
        cout << "No hay productos disponibles." << endl;
        return;
    }

    string codigo;
    int cantidad;
    bool encontrado = false;

    cout << "Ingrese el codigo del producto: ";
    cin >> codigo;

    for (int i = 0; i < N; i++) {
        if (p[i].codigo == codigo) {

            encontrado = true;

            cout << "\nProducto: " << p[i].nombre << endl;
            cout << "Precio: S/ " << p[i].precio << endl;
            cout << "Stock: " << p[i].stock << endl;

            do {
                cout << "Ingrese la cantidad a vender: ";
                cin >> cantidad;

                if (cantidad <= 0 || cantidad > p[i].stock) {
                    cout << "Cantidad invalida o stock insuficiente." << endl;
                }

            } while (cantidad <= 0 || cantidad > p[i].stock);

            Sale venta;

            venta.codigo = "V" + to_string(NV + 1);
            venta.codigoProducto = p[i].codigo;
            venta.nombreProducto = p[i].nombre;
            venta.cantidad = cantidad;
            venta.precioUnitario = p[i].precio;
            venta.total = cantidad * p[i].precio;

            cout << "\nTotal de la venta: S/ "
                 << fixed << setprecision(2)
                 << venta.total << endl;

            if (GuardarVenta(venta)) {

                Sale* aux = new Sale[NV + 1];

                for (int j = 0; j < NV; j++) {
                    aux[j] = v[j];
                }

                aux[NV] = venta;

                delete[] v;
                v = aux;
                NV++;

                p[i].stock -= cantidad;
                GuardarTodos(p, N);

                cout << "Venta registrada correctamente." << endl;
                cout << "Stock actualizado: " << p[i].stock << endl;
            }

            break;
        }
    }

    if (!encontrado) {
        cout << "Producto no encontrado." << endl;
    }
}

void MostrarVentas(Sale* v, int NV) {
    if (NV == 0) {
        cout << "No hay ventas registradas." << endl;
        return;
    }

    for (int i = 0; i < NV; i++) {
        cout << "\nVenta: " << v[i].codigo << endl;
        cout << "Producto: " << v[i].nombreProducto << endl;
        cout << "Cantidad: " << v[i].cantidad << endl;
        cout << "Precio unitario: S/ " << v[i].precioUnitario << endl;
        cout << "Total: S/ " << v[i].total << endl;
    }
}

// ==========================================
// FUNCIONES DE GASTOS
// ==========================================

void CargarGastos(Expense*& g, int& NG) {
    ifstream archivo("gastos.csv");

    if (!archivo.is_open()) {
        return;
    }

    Expense gasto;
    string monto;

    while (getline(archivo, gasto.codigo, ',') &&
           getline(archivo, gasto.concepto, ',') &&
           getline(archivo, monto)) {

        gasto.monto = stod(monto);

        Expense* aux = new Expense[NG + 1];

        for (int i = 0; i < NG; i++) {
            aux[i] = g[i];
        }

        aux[NG] = gasto;

        delete[] g;
        g = aux;
        NG++;
    }

    archivo.close();
}

bool GuardarGasto(Expense g) {
    ofstream archivo("gastos.csv", ios::app);

    if (!archivo.is_open()) {
        cout << "Error al guardar el gasto." << endl;
        return false;
    }

    archivo << g.codigo << ","
            << g.concepto << ","
            << g.monto << endl;

    archivo.close();
    return true;
}

void RegistrarGasto(Expense*& g, int& NG) {
    Expense gasto;

    gasto.codigo = "G" + to_string(NG + 1);

    cin.ignore();

    cout << "Ingrese el concepto del gasto: ";
    getline(cin, gasto.concepto);

    do {
        cout << "Ingrese el monto del gasto: ";
        cin >> gasto.monto;
    } while (gasto.monto <= 0);

    if (GuardarGasto(gasto)) {

        Expense* aux = new Expense[NG + 1];

        for (int i = 0; i < NG; i++) {
            aux[i] = g[i];
        }

        aux[NG] = gasto;

        delete[] g;
        g = aux;
        NG++;

        cout << "Gasto registrado correctamente." << endl;
    }
}

void MostrarGastos(Expense* g, int NG) {
    if (NG == 0) {
        cout << "No hay gastos registrados." << endl;
        return;
    }

    for (int i = 0; i < NG; i++) {
        cout << "\nCodigo: " << g[i].codigo << endl;
        cout << "Concepto: " << g[i].concepto << endl;
        cout << "Monto: S/ " << g[i].monto << endl;
    }
}

// ==========================================
// REPORTES
// ==========================================

void Reportes(Product* p, int N,
              Sale* v, int NV,
              Expense* g, int NG) {

    double ingresos = 0;
    double gastos = 0;

    for (int i = 0; i < NV; i++) {
        ingresos += v[i].total;
    }

    for (int i = 0; i < NG; i++) {
        gastos += g[i].monto;
    }

    cout << "\n========== REPORTE EMPRESARIAL ==========" << endl;

    cout << fixed << setprecision(2);

    cout << "Ingresos por ventas: S/ " << ingresos << endl;
    cout << "Gastos registrados: S/ " << gastos << endl;
    cout << "Saldo (ventas - gastos): S/ "
         << ingresos - gastos << endl;

    cout << "\n========== PRODUCTOS CON POCO STOCK ==========" << endl;

    bool pocoStock = false;

    for (int i = 0; i < N; i++) {
        if (p[i].stock <= 5) {
            cout << p[i].nombre
                 << " | Stock: " << p[i].stock << endl;
            pocoStock = true;
        }
    }

    if (!pocoStock) {
        cout << "No hay productos con poco stock." << endl;
    }

    cout << "\nCantidad de productos: " << N << endl;
    cout << "Cantidad de ventas: " << NV << endl;
    cout << "Cantidad de gastos: " << NG << endl;
}

// ==========================================
// PROGRAMA PRINCIPAL
// ==========================================

int main() {
    SetConsoleOutputCP(65001);

    int opcion;

    int N = 0;
    int NV = 0;
    int NG = 0;

    Product* p = nullptr;
    Sale* v = nullptr;
    Expense* g = nullptr;

    // Cargar los archivos al iniciar
    CargarProductos(p, N);
    CargarVentas(v, NV);
    CargarGastos(g, NG);

    cout << "\n===================================" << endl;
    cout << "       SISTEMA BUSINESSTECH" << endl;
    cout << "===================================" << endl;

    cout << "Productos cargados: " << N << endl;
    cout << "Ventas cargadas: " << NV << endl;
    cout << "Gastos cargados: " << NG << endl;

    do {
        cout << "\n============ MENU PRINCIPAL ============" << endl;
        cout << "1. Registrar productos" << endl;
        cout << "2. Mostrar productos" << endl;
        cout << "3. Buscar producto" << endl;
        cout << "4. Eliminar producto" << endl;
        cout << "5. Modificar producto" << endl;
        cout << "6. Gestionar inventario" << endl;
        cout << "7. Registrar venta" << endl;
        cout << "8. Mostrar ventas" << endl;
        cout << "9. Registrar gasto" << endl;
        cout << "10. Mostrar gastos" << endl;
        cout << "11. Reportes empresariales" << endl;
        cout << "12. Salir" << endl;

        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {

        case 1: {
            int cantidad;

            do {
                cout << "Cantidad de productos a registrar: ";
                cin >> cantidad;
            } while (cantidad <= 0);

            Product* aux = new Product[N + cantidad];

            for (int i = 0; i < N; i++) {
                aux[i] = p[i];
            }

            delete[] p;
            p = aux;

            int registrados = 0;

            for (int i = 0; i < cantidad; i++) {
                cout << "\nProducto " << i + 1 << endl;

                Product nuevo = Ingresar(p, N);

                if (GuardarProducto(nuevo)) {
                    p[N] = nuevo;
                    N++;
                    registrados++;
                    cout << "Producto guardado correctamente." << endl;
                }
                else {
                    cout << "No se pudo guardar el producto." << endl;
                }
            }

            cout << "\nProductos registrados: " << registrados << endl;
            break;
        }

        case 2: {
            if (N == 0) {
                cout << "No hay productos registrados." << endl;
            }
            else {
                for (int i = 0; i < N; i++) {
                    cout << "\nProducto " << i + 1 << endl;
                    Mostrar(p[i]);
                }
            }
            break;
        }

        case 3: {
            if (N == 0) {
                cout << "No hay productos registrados." << endl;
            }
            else {
                string codigo;
                cout << "Ingrese el codigo: ";
                cin >> codigo;
                Buscar(p, N, codigo);
            }
            break;
        }

        case 4: {
            if (N == 0) {
                cout << "No hay productos registrados." << endl;
            }
            else {
                string codigo;
                cout << "Ingrese el codigo a eliminar: ";
                cin >> codigo;

                if (Eliminar(p, N, codigo)) {
                    GuardarTodos(p, N);
                }
            }
            break;
        }

        case 5: {
            if (N == 0) {
                cout << "No hay productos registrados." << endl;
            }
            else {
                string codigo;
                cout << "Ingrese el codigo a modificar: ";
                cin >> codigo;

                if (Modificar(p, N, codigo)) {
                    GuardarTodos(p, N);
                }
            }
            break;
        }

        case 6:
            GestionarInventario(p, N);
            break;

        case 7:
            RegistrarVenta(p, N, v, NV);
            break;

        case 8:
            MostrarVentas(v, NV);
            break;

        case 9:
            RegistrarGasto(g, NG);
            break;

        case 10:
            MostrarGastos(g, NG);
            break;

        case 11:
            Reportes(p, N, v, NV, g, NG);
            break;

        case 12:
            cout << "Saliendo de BusinessTech..." << endl;
            break;

        default:
            cout << "Opcion invalida." << endl;
            break;
        }

    } while (opcion != 12);

    // Liberar memoria
    delete[] p;
    delete[] v;
    delete[] g;

    return 0;
}
