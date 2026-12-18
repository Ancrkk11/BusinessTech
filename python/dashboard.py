import pandas as pd
import matplotlib.pyplot as plt
import streamlit as st

from analizador import AnalizadorEmpresarial

# Configuracion de la pagina
st.set_page_config(page_title="BusinessTech", page_icon="📊", layout="wide")

st.title("📊 BusinessTech")
st.subheader("Panel de análisis y gestión empresarial")
st.caption("Los datos se leen de los archivos CSV generados por C++.")

# Cargar informacion
sistema = AnalizadorEmpresarial("datos")
sistema.cargar_todo()

if sistema.errores:
    for aviso in sistema.errores:
        st.warning(aviso)

# Indicadores principales
col1, col2, col3, col4 = st.columns(4)

col1.metric("Productos", len(sistema.productos))
col2.metric("Ingresos por ventas", f"S/ {sistema.total_ingresos():,.2f}")
col3.metric("Gastos", f"S/ {sistema.total_gastos():,.2f}")
col4.metric("Balance", f"S/ {sistema.balance():,.2f}")

st.divider()

# Inventario y productos con poco stock
izquierda, derecha = st.columns(2)

with izquierda:
    st.subheader("Inventario")

    if sistema.productos:
        df_productos = pd.DataFrame(
            [
                {
                    "Código": p.codigo,
                    "Nombre": p.nombre,
                    "Categoría": p.categoria,
                    "Precio (S/)": p.precio,
                    "Stock": p.stock,
                    "Valor inventario (S/)": p.valor_inventario(),
                }
                for p in sistema.productos
            ]
        )

        st.dataframe(df_productos, width="stretch", hide_index=True)

        st.metric("Valor total del inventario", f"S/ {sistema.valor_inventario():,.2f}")
    else:
        st.info("No hay productos cargados. Revisa la carpeta datos.")

with derecha:
    st.subheader("Productos con poco stock")

    bajos = sistema.productos_bajo_stock()

    if bajos:
        df_bajos = pd.DataFrame(
            [{"Producto": p.nombre, "Stock": p.stock} for p in bajos]
        )

        st.dataframe(df_bajos, width="stretch", hide_index=True)
    else:
        st.success("No hay productos con 5 unidades o menos.")

st.divider()

# Graficos empresariales
izquierda, derecha = st.columns(2)

with izquierda:
    st.subheader("Productos más vendidos")

    mas_vendidos = sistema.productos_mas_vendidos()

    if mas_vendidos:
        df_vendidos = pd.DataFrame(
            mas_vendidos, columns=["Producto", "Unidades vendidas"]
        )

        fig, ax = plt.subplots()

        ax.bar(df_vendidos["Producto"], df_vendidos["Unidades vendidas"])

        ax.set_ylabel("Unidades")
        ax.set_xlabel("Producto")
        ax.tick_params(axis="x", rotation=35)

        fig.tight_layout()
        st.pyplot(fig)
        plt.close(fig)
    else:
        st.info("Todavía no hay ventas para graficar.")

with derecha:
    st.subheader("Ingresos frente a gastos")

    df_finanzas = pd.DataFrame(
        {
            "Concepto": ["Ingresos", "Gastos"],
            "Monto (S/)": [sistema.total_ingresos(), sistema.total_gastos()],
        }
    )

    fig, ax = plt.subplots()

    ax.bar(df_finanzas["Concepto"], df_finanzas["Monto (S/)"])

    ax.set_ylabel("Soles (S/)")

    fig.tight_layout()
    st.pyplot(fig)
    plt.close(fig)

st.divider()

# Detalle de ventas
st.subheader("Detalle de ventas")

if sistema.ventas:
    df_ventas = pd.DataFrame(
        [
            {
                "Código": v.codigo,
                "Código producto": v.codigo_producto,
                "Producto": v.nombre_producto,
                "Cantidad": v.cantidad,
                "Precio unitario (S/)": v.precio_unitario,
                "Total (S/)": v.total,
            }
            for v in sistema.ventas
        ]
    )

    st.dataframe(df_ventas, width="stretch", hide_index=True)
else:
    st.info("No hay ventas registradas.")

# Detalle de gastos
st.subheader("Detalle de gastos")

if sistema.gastos:
    df_gastos = pd.DataFrame(
        [
            {"Código": g.codigo, "Concepto": g.concepto, "Monto (S/)": g.monto}
            for g in sistema.gastos
        ]
    )

    st.dataframe(df_gastos, width="stretch", hide_index=True)
else:
    st.info("No hay gastos registrados.")

st.caption(
    "Nota: el balance mostrado es ingresos por ventas menos gastos "
    "registrados; no representa utilidad contable neta."
)
