from time import time_ns, process_time_ns
import random

def random_string(length):
    return ''.join(chr(97 + random.getrandbits(5) % 26) for _ in range(length))

def measure_time(func, *args, run_count=300):

    start_time = time_ns()

    for _ in range(run_count):
        func(*args)

    end_time = time_ns()

    average_time = (end_time - start_time) / run_count / 1000
    print(f"Average time for {func.__name__}: {average_time:.2f} ms")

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
                and (str_1[i - 1] == str_2[j - 2]) \
                and (str_1[i - 2] == str_2[j - 1]):

                A[i][j] = min(A[i][j], 
                              A[i - 2][j - 2] + 1)

    return A[-1][-1]


def run_tests():
    for i in range(30, 35):
        print(f"String length - {i}:")
        str_len = i
        s1, s2 = random_string(str_len), random_string(str_len)
        measure_time(Levenshtein_dist, s1, s2)
        measure_time(Damerau_Levenshtein_dist, s1, s2)


run_tests()