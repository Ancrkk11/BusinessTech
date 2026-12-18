class Venta:
    def __init__(self, codigo, codigo_producto, nombre_producto,
                 cantidad, precio_unitario, total):
        self.codigo = codigo
        self.codigo_producto = codigo_producto
        self.nombre_producto = nombre_producto
        self.cantidad = int(cantidad)
        self.precio_unitario = float(precio_unitario)
        self.total = float(total)

    def __str__(self):
        return (
            f"{self.codigo} | {self.nombre_producto} | "
            f"Cantidad: {self.cantidad} | Total: S/ {self.total:.2f}"
        )
