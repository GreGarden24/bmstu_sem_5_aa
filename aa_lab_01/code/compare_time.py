from time import process_time_ns
import matplotlib.pyplot as plt 
from algorithms import Levenshtein_dist, Damerau_Levenshtein_dist, Damerau_Levenshtein_dist_recurs, Damerau_Levenshtein_dist_recurs_cache

ITERATIONS = 100
STR_LEN = 10

def gen_str(str_len):
    str_1 = "z" * str_len
    str_2 = "x" * str_len

    return str_1, str_2
    
def time_analysis_mcs(function, length):
    str_1, str_2 = gen_str(length)

    time_start = process_time_ns()

    for _ in range(ITERATIONS):
        function(str_1, str_2)

    time_stop = process_time_ns()

    return (time_stop - time_start) / ITERATIONS / 1000 

def print_table(sizes, time_lev, time_dam_lev, time_dam_lev_rec, time_dam_lev_cache):

    print("\n|  Длина  | Левенштейн | Дамерау-Левенштейн | Дамерау-Левенштейн рек | Дамерау-Левенштейн рек с кэш |\n" 
            "|---------|------------|--------------------|------------------------|------------------------------|")

    ind = 0
    for s in sizes:
        print("|%9d|%12.2e|%20.2e|%24.2e|%30.2e|"%(s, time_lev[ind], time_dam_lev[ind], time_dam_lev_rec[ind], time_dam_lev_cache[ind]))
        ind += 1

def draw_graph(sizes, time_lev, time_dam_lev, time_dam_lev_rec, time_dam_lev_cache):

    fig = plt.figure(figsize=(10, 6))
    plot = fig.add_subplot()
    plot.plot(sizes, time_lev, label = "Левенштейн")
    plot.plot(sizes, time_dam_lev, label = "Дамерау-Левенштейн")
    plot.plot(sizes, time_dam_lev_rec, label = "Дамерау-Левенштейн рекурсивый")
    plot.plot(sizes, time_dam_lev_cache, label = "Дамерау-Левенштейн рекурсивный с кэшированием")

    plt.title("Сравнение работы реализаций алгоритмов нахождения\nредакционного расстояния по времени")
    plt.ylabel("Время работы, мс")
    plt.xlabel("Длина строки")
    plt.xticks(sizes)
    plt.grid()
    plt.legend()
    
    plt.show()

def compare_time():
    
    time_lev = list()
    time_dam_lev = list()
    time_dam_lev_rec = list()
    time_dam_lev_cache = list()

    sizes = [i + 1 for i in range(STR_LEN)]

    for n in sizes:
        time_lev.append(time_analysis_mcs(Levenshtein_dist, n))
        time_dam_lev.append(time_analysis_mcs(Damerau_Levenshtein_dist, n))
        time_dam_lev_rec.append(time_analysis_mcs(Damerau_Levenshtein_dist_recurs, n))
        time_dam_lev_cache.append(time_analysis_mcs(Damerau_Levenshtein_dist_recurs_cache, n))

    print_table(sizes, time_lev, time_dam_lev, time_dam_lev_rec, time_dam_lev_cache)
    draw_graph(sizes, time_lev, time_dam_lev, time_dam_lev_rec, time_dam_lev_cache)



def main():
    compare_time()
           
if __name__ == "__main__": 
    main()