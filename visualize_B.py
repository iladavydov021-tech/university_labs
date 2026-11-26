import matplotlib.pyplot as plt
import numpy as np

f = open("plot_data_B.txt", "r")
d = f.readlines()
f.close()

planes = [list(map(float, d[i].split())) for i in range(3)]
px, py, pz = map(float, d[3].split())

# Создаём сетки для всех вариантов ориентации
x = np.linspace(px-3, px+3, 20)
y = np.linspace(py-3, py+3, 20)
z = np.linspace(pz-3, pz+3, 20)
xx, yy = np.meshgrid(x, y)
xx2, zz = np.meshgrid(x, z)
yy2, zz2 = np.meshgrid(y, z)

fig = plt.figure()
ax = fig.add_subplot(111, projection='3d')
colors = ['cyan', 'magenta', 'yellow']  # Разные цвета, чтобы плоскости не сливались

for i, (a, b, c, val) in enumerate(planes):
    if abs(c) > 1e-6:
        # Обычная плоскость: z = (d - ax - by) / c
        ax.plot_surface(xx, yy, (val - a*xx - b*yy)/c, alpha=0.4, color=colors[i])
    elif abs(b) > 1e-6:
        # Вертикальная (c=0): y = (d - ax - cz) / b
        ax.plot_surface(xx2, (val - a*xx2 - c*zz)/b, zz, alpha=0.4, color=colors[i])
    else:
        # Параллельная YZ (b=0, c=0): x = d / a
        ax.plot_surface(np.full_like(yy2, val/a), yy2, zz2, alpha=0.4, color=colors[i])

ax.scatter([px], [py], [pz], color='red', s=100, label='Точка')
ax.set_xlabel('X'); ax.set_ylabel('Y'); ax.set_zlabel('Z')
ax.legend()
plt.savefig("result_B.png", dpi=200)
plt.show()