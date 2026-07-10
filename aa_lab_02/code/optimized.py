# Алгоритм Винограда умножения матриц (оптимизированный)
def optimized_mm(A, B):
    Arows = len(A)
    Acols = len(A[0])
    Brows = len(B)
    Bcols = len(B[0])
    MulH = [0] * Arows
    MulV = [0] * Bcols
    C = [[0] * Bcols for i in range(Arows)]

    # Введем декремент вместо MulH[i] = MulH[i] + ... и двоичный сдвиг влево вместо операции * 2
    for i in range(Arows):
        for j in range(Acols // 2):
            MulH[i] -= A[i][j << 1] * A[i][(j << 1) + 1]

    # Введем декремент вместо MulV[i] = MulV[i] + ... и двоичный сдвиг влево вместо операции * 2
    for i in range(Bcols):
        for j in range(Brows // 2):
            MulV[i] -= B[j << 1][i] * B[(j << 1) + 1][i]
    
    # Объединим 3 и 4 части алгоритма Винограда
    flag = Acols % 2 == 1
    for i in range(Arows):
        for j in range(Bcols):
            C[i][j] = MulH[i] + MulV[j]
            for k in range(Acols // 2):
                C[i][j] = C[i][j] + (A[i][k << 1] + B[(k << 1) + 1][j]) * (A[i][(k << 1) + 1] + B[k << 1][j])

            if flag:
                C[i][j] = C[i][j] + A[i][Acols - 1] * B[Brows - 1][j]
    
    return C

# A = [[0, 1 ,2],
#      [7, 3 ,1]]

# B = [[4, 2],
#      [6, 3],
#      [9, 9]]

# print(optimized_mm(A, B))
