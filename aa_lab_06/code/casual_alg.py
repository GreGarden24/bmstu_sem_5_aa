from itertools import *
from matrix_io import *

def tsp_casual(matrix):
    n = len(matrix)
    cities = range(n)
    min_cost = float('inf')
    best_route = None


    for route in permutations(cities):
        cost = 0
        
        for i in range(n - 1):
            cost += matrix[route[i]][route[i + 1]]
        
        if cost < min_cost:
            min_cost = cost
            best_route = route

    return min_cost, list(best_route)

if __name__ == "__main__":
    matrix = read_matrix_file("./input/matrix_10_100_300_1.txt")
    
    min_cost, best_route = tsp_casual(matrix)
    print("Кратчайший путь: ", best_route)
    print("Минимальная стоимость пути:", min_cost)
