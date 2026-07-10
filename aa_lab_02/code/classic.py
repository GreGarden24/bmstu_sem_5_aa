# Классический алгоритм умножения матриц
def classic_mm(A, B):
    C = [[0] * len(B[0]) for i in range(len(A))]

    for i in range(len(A)):
        for j in range(len(B[0])):
            C[i][j] = 0
            for k in range(len(A[0])):
                C[i][j] = C[i][j] + A[i][k] * B[k][j]
                
    return C

# A = [[0, 1 ,2],
#      [7, 3 ,1]]

# B = [[4, 2],
#      [6, 3],
#      [9, 9]]

# print(classic_mm(A, B))
