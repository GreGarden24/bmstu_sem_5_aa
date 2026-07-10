from random import *

def matrix_gen(size, start, end):
    A = [[0] * size for _ in range(size)]

    for i in range(size):
        for j in range(i + 1, size):
            A[i][j] = randint(start, end)
            A[j][i] = randint(start, end)

    return A


def matrix_file_gen(size, start, end):
    A = matrix_gen(size, start, end)
    with open("./input/matrix_" + str(size) + "_" + str(start) + "_" + str(end) + ".txt", "w") as f:
        for i in range(size):
            string = ""
            for num in A[i]:
                string += str(num) + ' '
                
            f.write(string[:-1] + '\n')

if __name__ == "__main__":
    matrix_file_gen(10, 100, 300)