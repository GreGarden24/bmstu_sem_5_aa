from matrix_io import read_matrix_file
from casual_alg import tsp_casual
from ant_alg import tsp_ant_colony


def parametrisation():

    params = [0.1, 0.25, 0.5, 0.75, 0.9]
    days  = [100, 200, 300, 500, 1000]

    matrix1 = read_matrix_file("./input/matrix_10_100_300_1.txt")
    matrix2 = read_matrix_file("./input/matrix_10_100_300_2.txt")
    matrix3 = read_matrix_file("./input/matrix_10_100_300_3.txt")
    matrixes = [matrix1, matrix2, matrix3]

    answer1, _ = tsp_casual(matrix1)
    answer2, _ = tsp_casual(matrix2)
    answer3, _ = tsp_casual(matrix3)
    answers = [answer1, answer2, answer3]

    file1 = open("./output/parametrisation_1.txt", "w")
    file2 = open("./output/parametrisation_2.txt", "w")
    file3 = open("./output/parametrisation_3.txt", "w")
    files = [file1, file2, file3]

    print()

    for alpha in params:
        beta = 1 - alpha
        for evaporation_rate in params:
            for day in days:
                for i in range(3):
                    results = []
                    for _ in range(10):
                        ant_res, _ = tsp_ant_colony(matrixes[i], day, alpha, beta, evaporation_rate, 9999999)

                        results.append(abs(answers[i]-ant_res))

                    results.sort()    
                    files[i].write(f"{alpha} {evaporation_rate} {day} {results[9]} {results[4]} {sum(results)/10}\n")
                    print(f"\r{alpha}, {evaporation_rate}, {day}", end = "")
            
    file1.close()
    file2.close()
    file3.close()

if __name__ == "__main__":
    parametrisation()