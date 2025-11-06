import os
import subprocess
import random
import csv
import matplotlib.pyplot as plt
import numpy as np

# --- CONFIGURACIÓN ---
EJECUTABLE = "./mochila"
CARPETA_INSTANCIAS = "archivos/instancias"
CARPETA_RESULTADOS = "archivos/resultados"
NUM_INSTANCIAS = 1000
PESOMIN, PESOMAX = 1, 20
VALORMIN, VALORMAX = 10, 100
CAPACIDAD = 100
SEMILLA_BASE = 845309

os.makedirs(CARPETA_INSTANCIAS, exist_ok=True)
os.makedirs(CARPETA_RESULTADOS, exist_ok=True)

# --- GENERAR INSTANCIAS ALEATORIAS ---
print("Generando instancias...")
instancias = []
for i in range(1, NUM_INSTANCIAS + 1):
    n = random.randint(5, 100) 
    archivo = f"{CARPETA_INSTANCIAS}/inst_{i}.txt"
    semilla = SEMILLA_BASE + i
    subprocess.run([
        EJECUTABLE, "generar", archivo, str(n), str(CAPACIDAD),
        str(PESOMIN), str(PESOMAX), str(VALORMIN), str(VALORMAX), str(semilla)
    ], check=True)
    instancias.append((archivo, n))

# --- CREAR ARCHIVOS PARA EXPERIMENTOS ---
csv_dp = f"{CARPETA_RESULTADOS}/resultados_dp.csv"
csv_brute = f"{CARPETA_RESULTADOS}/resultados_brute.csv"

# Crear lista de nombres de archivo (solo las rutas)
archivos = [inst for inst, _ in instancias]

# --- EJECUTAR EXPERIMENTOS ---
print("Ejecutando algoritmo DP...")
subprocess.run([EJECUTABLE, "experimento", *archivos, csv_dp, "dp"], check=True)

print("Ejecutando algoritmo a Fuerza Bruta...")
subprocess.run([EJECUTABLE, "experimento", *archivos, csv_brute, "brute"], check=True)

# --- LEER RESULTADOS ---
def leer_csv(ruta):
    resultados = []
    with open(ruta, newline='') as csvfile:
        lector = csv.reader(csvfile)
        next(lector)  # omitir encabezado
        for fila in lector:
            n = int(fila[1])
            tiempo = float(fila[5])
            instrucciones = int(fila[4])
            resultados.append((n, tiempo, instrucciones))
    return resultados

print("Leyendo resultados...")
resultados_dp = leer_csv(csv_dp)
resultados_brute = leer_csv(csv_brute)

# --- ORDENAR POR TAMAÑO ---
print("Ordenando resultados...")
resultados_dp.sort(key=lambda x: x[0])
resultados_brute.sort(key=lambda x: x[0])

# --- EXTRAER DATOS ---
n_dp = [r[0] for r in resultados_dp]
t_dp = [r[1] for r in resultados_dp]
n_brute = [r[0] for r in resultados_brute]
t_brute = [r[1] for r in resultados_brute]

# --- FUNCIONES TEÓRICAS ---
f_dp = np.array([(n*100) for n in n_dp]) # Programación dinámica: O(nW) W=100
f_brute = np.array([(2**n) for n in n_brute]) # Fuerza bruta: O(2^n)

# --- GRAFICAR ---
print("Graficando resultados...")
C_dp = max(t_dp) / max(f_dp)
C_brute = max(t_brute) / max(f_brute)

plt.figure(figsize=(10, 10))
plt.title("Comparación teórica vs experimental — Problema de la Mochila")
plt.plot(n_dp, t_dp, "bo-", label="DP (experimental)")
plt.plot(n_dp, f_dp * C_dp, "b--", label=f"C·n² (teórico)")
plt.plot(n_brute, t_brute, "ro-", label="Fuerza Bruta (experimental)")
plt.plot(n_brute, f_brute * C_brute, "r--", label=f"C·2ⁿ (teórico)")
plt.xlabel("Tamaño del problema (n)")
plt.ylabel("Tiempo (s)")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig(f"{CARPETA_RESULTADOS}/comparacion_algoritmos.png", dpi=300, bbox_inches='tight')
print(f"Gráfica guardada en {CARPETA_RESULTADOS}/comparacion_algoritmos.png")

# Gráfica solo de Programación Dinámica
plt.figure(figsize=(10, 10))
plt.title("Análisis de Programación Dinámica — Problema de la Mochila")
plt.plot(n_dp, t_dp, "o", label="DP (experimental)", markersize=6)
plt.plot(n_dp, f_dp * C_dp, "b--", label=f"C·n² (teórico)", linewidth=2)

plt.xlabel("Tamaño del problema (n)")
plt.ylabel("Tiempo (s)")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig(f"{CARPETA_RESULTADOS}/comparacion_dp.png", dpi=300, bbox_inches='tight')
print(f"Gráfica de DP guardada en {CARPETA_RESULTADOS}/comparacion_dp.png")
