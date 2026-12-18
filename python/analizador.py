import csv
from pathlib import Path

from producto import Producto
from venta import Venta
from gasto import Gasto

class AnalizadorEmpresarial:
    def __init__(self, carpeta_datos="datos"):
        self.carpeta_datos = Path(carpeta_datos)
        self.productos = []
        self.ventas = []
        self.gastos = []
        self.errores = []

    def _leer_csv(self, nombre_archivo):
        ruta = self.carpeta_datos / nombre_archivo
        if not ruta.exists():
            self.errores.append(
                f"No se encontró {ruta}. Copia el CSV generado por C++ a la carpeta datos."
            )
            return []

        filas = []
        try:
            with ruta.open("r", encoding="utf-8-sig", newline="") as archivo:
                lector = csv.reader(archivo)
                for numero, fila in enumerate(lector, start=1):
                    if not fila or all(not campo.strip() for campo in fila):
                        continue
                    filas.append((numero, fila))
        except OSError as error:
            self.errores.append(f"No se pudo leer {ruta}: {error}")
        return filas

    def cargar_productos(self):
        self.productos = []
        for numero, fila in self._leer_csv("productos.csv"):
            try:
                if len(fila) != 5:
                    raise ValueError("se esperaban 5 columnas")
                self.productos.append(
                    Producto(fila[0].strip(), fila[1].strip(), fila[2].strip(),
                             float(fila[3]), int(fila[4]))
                )
            except (ValueError, IndexError) as error:
                self.errores.append(f"productos.csv, fila {numero}: registro omitido ({error}).")
        return self.productos

    def cargar_ventas(self):
        self.ventas = []
        for numero, fila in self._leer_csv("ventas.csv"):
            try:
                if len(fila) != 6:
                    raise ValueError("se esperaban 6 columnas")
                self.ventas.append(
                    Venta(fila[0].strip(), fila[1].strip(), fila[2].strip(),
                          int(fila[3]), float(fila[4]), float(fila[5]))
                )
            except (ValueError, IndexError) as error:
                self.errores.append(f"ventas.csv, fila {numero}: registro omitido ({error}).")
        return self.ventas

    def cargar_gastos(self):
        self.gastos = []
        for numero, fila in self._leer_csv("gastos.csv"):
            try:
                if len(fila) != 3:
                    raise ValueError("se esperaban 3 columnas")
                self.gastos.append(
                    Gasto(fila[0].strip(), fila[1].strip(), float(fila[2]))
                )
            except (ValueError, IndexError) as error:
                self.errores.append(f"gastos.csv, fila {numero}: registro omitido ({error}).")
        return self.gastos

    def cargar_todo(self):
        self.errores = []
        self.cargar_productos()
        self.cargar_ventas()
        self.cargar_gastos()

    def total_ingresos(self):
        return sum(venta.total for venta in self.ventas)

    def total_gastos(self):
        return sum(gasto.monto for gasto in self.gastos)

    def balance(self):
        return self.total_ingresos() - self.total_gastos()

    def valor_inventario(self):
        return sum(producto.valor_inventario() for producto in self.productos)

    def productos_bajo_stock(self, limite=5):
        return [p for p in self.productos if p.stock <= limite]

    def productos_mas_vendidos(self):
        cantidades = {}
        nombres = {}
        for venta in self.ventas:
            codigo = venta.codigo_producto
            cantidades[codigo] = cantidades.get(codigo, 0) + venta.cantidad
            nombres[codigo] = venta.nombre_producto
        return sorted(
            [(nombres[codigo], cantidad) for codigo, cantidad in cantidades.items()],
            key=lambda elemento: elemento[1],
            reverse=True
        )

    def imprimir_reporte(self):
        print("\n" + "=" * 48)
        print("             REPORTE BUSINESSTECH")
        print("=" * 48)
        print(f"Productos registrados:       {len(self.productos)}")
        print(f"Ventas registradas:          {len(self.ventas)}")
        print(f"Gastos registrados:          {len(self.gastos)}")
        print("-" * 48)
        print(f"Valor del inventario:        S/ {self.valor_inventario():.2f}")
        print(f"Ingresos por ventas:         S/ {self.total_ingresos():.2f}")
        print(f"Gastos registrados:          S/ {self.total_gastos():.2f}")
        print(f"Balance (ventas - gastos):   S/ {self.balance():.2f}")
        print("-" * 48)

        print("PRODUCTOS CON POCO STOCK (5 unidades o menos)")
        bajos = self.productos_bajo_stock()
        if bajos:
            for producto in bajos:
                print(f"- {producto.nombre}: {producto.stock} unidades")
        else:
            print("No hay productos con poco stock.")

        print("\nPRODUCTOS MAS VENDIDOS")
        mas_vendidos = self.productos_mas_vendidos()
        if mas_vendidos:
            for nombre, cantidad in mas_vendidos:
                print(f"- {nombre}: {cantidad} unidades")
        else:
            print("Todavía no hay ventas registradas.")

        if self.errores:
            print("\nAVISOS")
            for error in self.errores:
                print(f"- {error}")
        print("=" * 48)
