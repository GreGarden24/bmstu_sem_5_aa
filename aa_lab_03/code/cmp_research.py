from random import randint, shuffle
from linear_find import linear_list_find
from binary_find import binary_list_find
import matplotlib.pyplot as plt
var = 1033

def draw_histograms(cmp_c, cmp_b):
    inds = [i for i in range(0, var, 43)] 

    plt.bar(inds, cmp_c, width=43, color='white', edgecolor='black')
    plt.xticks([i for i in range(0, var, 86)])
    plt.xlabel('Индекс искомого элемента')
    plt.ylabel('Количество сравнений')
    plt.title('Линейный поиск')

    plt.tight_layout()
    plt.show()

    plt.bar(inds, cmp_b, width=43, color='white', edgecolor='black')
    plt.xticks([i for i in range(0, var, 86)])
    plt.yticks([i for i in range(0, 21, 2)])
    plt.xlabel('Индекс искомого элемента')
    plt.ylabel('Количество сравнений')
    plt.title('Бинарный поиск')

    plt.tight_layout()
    plt.show()

    data_dict = dict(zip(inds, cmp_b))
    sorted_dict = dict(sorted(data_dict.items(), key=lambda item: item[1]))
    sorted_inds = list(sorted_dict.keys())
    sorted_cmp_b = list(sorted_dict.values())

    plt.bar(inds, sorted_cmp_b, width=43, color='white', edgecolor='black')
    plt.xticks(inds, sorted_inds)
    plt.yticks([i for i in range(0, 23, 2)])
    plt.xlabel('Индекс искомого элемента')
    plt.ylabel('Количество сравнений')
    plt.title('Бинарный поиск')

    plt.tight_layout()
    plt.show()

def compares_research():
    def rand_int_list(N):
        list = [randint(i * 100 + 1, i * 100 + 100) for i in range(N)]
        shuffle(list)
        return list
    
    A = rand_int_list(var)
    B = sorted(A)
    cas_cmp = []
    bin_cmp = []
    for i in range(0, var, 43):
        _, cmp_c = linear_list_find(A, A[i])
        _, cmp_b = binary_list_find(B, B[i])
        cas_cmp.append(cmp_c)
        bin_cmp.append(cmp_b)
    draw_histograms(cas_cmp, bin_cmp)


compares_research()
