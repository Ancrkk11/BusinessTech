from analizador import AnalizadorEmpresarial


def mostrar_productos(sistema):
    print("\n========== INVENTARIO ==========")
    if not sistema.productos:
        print("No hay productos para mostrar.")
        return
    for producto in sistema.productos:
        print(producto)
        print(f"   Valor en inventario: S/ {producto.valor_inventario():.2f}")


def mostrar_ventas(sistema):
    print("\n========== VENTAS ==========")
    if not sistema.ventas:
        print("No hay ventas registradas.")
        return
    for venta in sistema.ventas:
        print(venta)


def mostrar_gastos(sistema):
    print("\n========== GASTOS ==========")
    if not sistema.gastos:
        print("No hay gastos registrados.")
        return
    for gasto in sistema.gastos:
        print(gasto)


def menu():
    sistema = AnalizadorEmpresarial("datos")
    sistema.cargar_todo()

    while True:
        print("\n======================================")
        print("       BUSINESSTECH - PYTHON")
        print("======================================")
        print("1. Mostrar productos e inventario")
        print("2. Mostrar ventas")
        print("3. Mostrar gastos")
        print("4. Reporte empresarial")
        print("5. Recargar archivos CSV")
        print("0. Salir")

        opcion = input("Seleccione una opción: ").strip()

        if opcion == "1":
            mostrar_productos(sistema)
        elif opcion == "2":
            mostrar_ventas(sistema)
        elif opcion == "3":
            mostrar_gastos(sistema)
        elif opcion == "4":
            sistema.imprimir_reporte()
        elif opcion == "5":
            sistema.cargar_todo()
            print("Datos recargados desde los archivos CSV.")
        elif opcion == "0":
            print("Cerrando BusinessTech. ¡Hasta pronto!")
            break
        else:
            print("Opción inválida. Intente nuevamente.")

        if sistema.errores:
            print("\nAvisos de archivos:")
            for error in sistema.errores:
                print("-", error)


if __name__ == "__main__":
    menu()
