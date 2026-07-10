# Алгоритм Винограда умножения матриц (не оптимизированный)
def vinograd_mm(A, B):
    Arows = len(A)
    Acols = len(A[0])
    Brows = len(B)
    Bcols = len(B[0])
    MulH = [0] * Arows
    MulV = [0] * Bcols
    C = [[0] * Bcols for i in range(Arows)]

    for i in range(Arows):
        for j in range(Acols // 2):
            MulH[i] = MulH[i] + A[i][2 * j] * A[i][2 * j + 1]

    for i in range(Bcols):
        for j in range(Brows // 2):
            MulV[i] = MulV[i] + B[2 * j][i] * B[2 * j + 1][i]
    
    for i in range(Arows):
        for j in range(Bcols):
            C[i][j] = - MulH[i] - MulV[j]
            for k in range(Acols // 2):
                C[i][j] = C[i][j] + (A[i][2 * k] + B[2 * k + 1][j]) * (A[i][2 * k + 1] + B[2 * k][j])

    if Acols % 2 == 1:
        for i in range(Arows):
            for j in range(Bcols):
                C[i][j] = C[i][j] + A[i][Acols - 1] * B[Brows - 1][j]

    return C

# A = [[0, 1 ,2],
#      [7, 3 ,1]]

# B = [[4, 2],
#      [6, 3],
#      [9, 9]]

# print(vinograd_mm(A, B))
