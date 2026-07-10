from random import *
from matrix_io import *

def tsp_ant_colony(matrix, days, alpha, beta, evaporation_rate, max_cost, pheromone_min = 0.01):
    num_cities = len(matrix)
    if num_cities == 1:
        return [0], matrix[0][0]
    
    pheromone = [[1] * num_cities for _ in range(num_cities)]
    min_cost = float('inf')
    best_route = None
    q = sum(sum(matrix[i]) for i in range(num_cities)) / (num_cities * (num_cities - 1))

    def choose_next_city(cur_city, visited):
        probs = [0] * num_cities
        for i in range(num_cities):
            if i not in visited:
                probs[i] = (1 / matrix[cur_city][i]) ** alpha * pheromone[cur_city][i] ** beta
        
        psum = sum(probs)
        for i in range(num_cities):
            probs[i] /= psum
            
        next_city = choices([i for i in range(num_cities)], weights=probs)[0]
        
        return next_city
    
    def pheromone_update(routes, costs):
        for i in range(num_cities):
            for j in range(num_cities):
                d = 0
                
                for k in range(num_cities):
                    if costs[k] <= max_cost:
                        if routes[k].index(i) == routes[k].index(j) - 1:
                            d += q / costs[k]
                
                new_pheromone = pheromone[i][j] * (1 - evaporation_rate) + d
                pheromone[i][j] = max(new_pheromone, pheromone_min)

    for _ in range(days):
        routes = []
        costs = []
        
        for i in range(num_cities):
            cur_city = i
            visited = [cur_city]
            route = [cur_city]
            cost = 0

            while len(visited) < num_cities:
                next_city = choose_next_city(cur_city, visited)
                visited.append(next_city)
                route.append(next_city)
                cost += matrix[cur_city][next_city]
                cur_city = next_city
                if cost > max_cost:
                    break
                
            routes.append(route)
            costs.append(cost)
        
        for i, cost in enumerate(costs):
            if len(routes[i]) == num_cities and cost < min_cost:
                min_cost = cost
                best_route = routes[i]
        pheromone_update(routes, costs)

    return min_cost, best_route


if __name__ == "__main__":
    matrix = read_matrix_file("./input/matrix_10_100_300_1.txt")
        
    days = 1000  # Кол-во дней
    alpha = 0.25  # Жадность
    beta = 1 - alpha   # Стадность
    evaporation_rate = 0.25  # Коэффициент испарения феромонов
    max_cost = 30000  # Лимит стоимости

    min_cost, best_route = tsp_ant_colony(matrix, days, alpha, beta, evaporation_rate, max_cost)
    print("Кратчайший путь: ", best_route)
    print("Минимальная стоимость пути:", min_cost)
