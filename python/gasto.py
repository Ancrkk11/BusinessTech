class Gasto:
    def __init__(self, codigo, concepto, monto):
        self.codigo = codigo
        self.concepto = concepto
        self.monto = float(monto)

    def __str__(self):
        return f"{self.codigo} | {self.concepto} | S/ {self.monto:.2f}"
