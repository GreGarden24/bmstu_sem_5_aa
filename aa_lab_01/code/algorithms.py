def Levenshtein_dist(str_1, str_2):
    len_1 = len(str_1)
    len_2 = len(str_2)

    A = [[i + j for j in range(len_2 + 1)] 
                for i in range(len_1 + 1)]

    for i in range(1, len_1 + 1):
        for j in range(1, len_2 + 1):

            A[i][j] = min(A[i - 1][j] + 1,
                          A[i][j - 1] + 1,
                          A[i - 1][j - 1] + 
                          (0 if str_1[i - 1] == str_2[j - 1] else 1))

    return A[-1][-1]

def Damerau_Levenshtein_dist(str_1, str_2):
    len_1 = len(str_1)
    len_2 = len(str_2)

    A = [[i + j for j in range(len_2 + 1)] 
                for i in range(len_1 + 1)]
    
    for i in range(1, len_1 + 1):
        for j in range(1, len_2 + 1):

            A[i][j] = min(A[i - 1][j] + 1,
                          A[i][j - 1] + 1,
                          A[i - 1][j - 1] + 
                          (0 if str_1[i - 1] == str_2[j - 1] else 1))

            if (i > 1 and j > 1) \
                and (str_1[i - 1] == str_2[j -2 ]) \
                and (str_1[i - 2] == str_2[j - 1]):

                A[i][j] = min(A[i][j], 
                              A[i - 2][j - 2] + 1)

    return A[-1][-1]

def Damerau_Levenshtein_dist_recurs(str_1, str_2):
    len_1 = len(str_1)
    len_2 = len(str_2)

    if len_1 == 0 or len_2 == 0:
        return abs(len_1 - len_2)

    result = min(Damerau_Levenshtein_dist_recurs(str_1, str_2[:-1]) + 1,
                 Damerau_Levenshtein_dist_recurs(str_1[:-1], str_2) + 1,
                 Damerau_Levenshtein_dist_recurs(str_1[:-1], str_2[:-1]) + 
                                                (0 if str_1[-1] == str_2[-1] else 1))

    if (len_1 > 1 and len_2 > 1) \
        and (str_1[-1] == str_2[-2]) \
        and (str_1[-2] == str_2[-1]):

        return min(Damerau_Levenshtein_dist_recurs(str_1[:-2], str_2[:-2]) + 1, result)

    return result
    
def Damerau_Levenshtein_dist_recurs_cache(str_1 , str_2):
    def recursive_part(str_1, str_2, A):
        len_1 = len(str_1)
        len_2 = len(str_2)

        if len_1 == 0 or len_2 == 0:
            A[len_1][len_2] = max(len_1, len_2)
        else:
            if A[len_1][len_2 - 1] == -1:
                recursive_part(str_1, str_2[:-1], A)

            if A[len_1 - 1][len_2] == -1:
                recursive_part(str_1[:-1], str_2, A)

            if A[len_1 - 1][len_2 - 1] == -1:
                recursive_part(str_1[:-1], str_2[:-1], A)

            A[len_1][len_2] = min(A[len_1][len_2 - 1] + 1,
                                  A[len_1 - 1][len_2] + 1,
                                  A[len_1 - 1][len_2 - 1] + 
                                  (0 if str_1[-1] == str_2[-1] else 1))

            if (len_1 > 1 and len_2 > 1) \
                and (str_1[-1] == str_2[-2]) \
                and (str_1[-2] == str_2[-1]):

                A[len_1][len_2] = min(A[len_1][len_2], 
                                      A[len_1 - 2][len_2 - 2] + 1)
        return        

    len_1 = len(str_1)
    len_2 = len(str_2)

    A = [[-1 for j in range(len_2 + 1)] 
             for i in range(len_1 + 1)]
    recursive_part(str_1, str_2, A)

    return A[-1][-1]

""" def test(str_1, str_2):
    print(Levenshtein_dist(str_1, str_2), Damerau_Levenshtein_dist(str_1, str_2), Damerau_Levenshtein_dist_recurs(str_1, str_2), Damerau_Levenshtein_dist_recurs_cache(str_1 , str_2))

print(test("", ""))
print(test("Hello", "Hello"))
print(test("aple", "appple"))
print(test("привет", "пирвкт"))
print(test("JuiCe", "juice"))
print(test("дорога", "дороаг"))
print(test("пшница", "пешница"))
print(test("вал", "лава"))
print(test("", "Timings"))
print(test("algoS", "algSa")) """