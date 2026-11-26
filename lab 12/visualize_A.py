import matplotlib.pyplot as plt
import numpy as np

# 1. Чтение файла
f = open("plot_data_A.txt", "r")
data = f.readlines()
f.close()

# 2. Распаковка данных
a1, b1, c1 = map(float, data[0].split())
a2, b2, c2 = map(float, data[1].split())
px, py = map(float, data[2].split())

# 3. Подготовка диапазона X (от -5 до +5 относительно точки)
x = np.linspace(px - 5, px + 5, 400)

# 4. Вычисление Y для обеих прямых (y = (c - a*x) / b)
y1 = (c1 - a1 * x) / b1
y2 = (c2 - a2 * x) / b2

# 5. Построение графика
plt.figure(figsize=(8, 7))
plt.plot(x, y1, "blue", label="Line 1")
plt.plot(x, y2, "green", label="Line 2")
plt.plot(px, py, "ro", label="Intersection")
plt.grid(True, alpha=0.3)
plt.legend()
plt.title("Intersection")
plt.axis("equal")
plt.savefig("result_A.png", dpi=200)
plt.show()