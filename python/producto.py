class Producto:
    def __init__(self, codigo, nombre, categoria, precio, stock):
        self.codigo = codigo
        self.nombre = nombre
        self.categoria = categoria
        self.precio = float(precio)
        self.stock = int(stock)

    def valor_inventario(self):
        return self.precio * self.stock

    def __str__(self):
        return (
            f"{self.codigo} | {self.nombre} | {self.categoria} | "
            f"S/ {self.precio:.2f} | Stock: {self.stock}"
        )
