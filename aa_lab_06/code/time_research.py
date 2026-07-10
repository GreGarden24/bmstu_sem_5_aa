from time import process_time
import matplotlib.pyplot as plt

from matrix_gen import matrix_gen
from casual_alg import tsp_casual
from ant_alg import tsp_ant_colony

sizes = [i for i in range(3, 11)]
iterations = 10

casual_avg_times = []
ant_avg_times = []

for size in sizes:
    casual_times = []
    ant_times = []

    A = matrix_gen(size, 1, 1000)
    for _ in range(iterations):
        
        start = process_time()
        _, _ = tsp_casual(A)
        end = process_time()
        casual_times.append((end - start) * 1000)

        start = process_time()
        _, _ = tsp_ant_colony(A, 100, 0.5, 0.5, 0.5, 99999)
        end = process_time()
        ant_times.append((end - start) * 1000)

    casual_avg_times.append(sum(casual_times) / iterations)
    ant_avg_times.append(sum(ant_times) / iterations)


print("Размеры матриц:", *sizes)
print("Полный перебор:", *casual_avg_times)
print("Муравьиный алг:", *ant_avg_times)

plt.figure(figsize=(10, 6))
plt.plot(sizes, casual_avg_times, label="Алгоритм полного перебора", marker='s', color="black")
plt.plot(sizes, ant_avg_times, label="Муравьиный алгоритм", marker='o', color="black")

plt.title("График зависимости времени выполнения алгоритмов от количества портов")
plt.ylabel("Время выполнения, мс")
plt.xlabel("Количество городов")
plt.legend()
plt.grid()
plt.show()
