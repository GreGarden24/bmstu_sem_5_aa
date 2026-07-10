from time import process_time_ns
import random
import matplotlib.pyplot as plt
from classic import classic_mm
from vinograd import vinograd_mm
from optimized import optimized_mm

ITERATIONS = 100
SIZE = 30

def gen_matrix(size):
	return [[random.randint(-100, 100) for _ in range(size)] for _ in range(size)]


def time_analysis_mcs(function, A, B):

	time_start = process_time_ns()

	for _ in range(ITERATIONS):
		function(A, B)

	time_stop = process_time_ns()

	return (time_stop - time_start) / ITERATIONS / 1000

def draw_graph(sizes, time_classic, time_vinograd, time_optimized):

	plt.figure(figsize=(10, 6))

	plt.plot(sizes, time_classic, label='Классический', color='black', linestyle='-')
	plt.plot(sizes, time_vinograd, label='Виноград', color='black', linestyle='--')
	plt.plot(sizes, time_optimized, label='Оптимизированный', color='black', linestyle='-.')

	plt.xticks(sizes)
	plt.title('Время выполнения алгоритмов в зависимости от размерности матрицы')
	plt.xlabel('Размерность матрицы')
	plt.ylabel('Среднее время (мкс)')
	plt.legend()
	plt.grid(True)

	plt.show()

def compare_time():
	
	time_classic = list()
	time_vinograd = list()
	time_optimized = list()

	sizes = [i for i in range(1, SIZE, 2)]
	
	for n in sizes:
		A = gen_matrix(n)
		B = gen_matrix(n)
		time_classic.append(time_analysis_mcs(classic_mm, A, B))
		time_vinograd.append(time_analysis_mcs(vinograd_mm, A, B))
		time_optimized.append(time_analysis_mcs(optimized_mm, A, B))
	
	print(time_classic, time_vinograd, time_optimized)
	draw_graph(sizes, time_classic, time_vinograd, time_optimized)


def main():
	compare_time()
		   
if __name__ == "__main__": 
	main()
