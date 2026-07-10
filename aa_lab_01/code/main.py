from algorithms import Levenshtein_dist, Damerau_Levenshtein_dist, Damerau_Levenshtein_dist_recurs, Damerau_Levenshtein_dist_recurs_cache
from compare_time import compare_time

menu_msg = "\n\
-------------------------Меню-----------------------\n\
| 1. Расстояние Левенштейна                        |\n\
| 2. Расстояние Дамерау-Левенштейна                |\n\
| 3. Расстояние Дамерау-Левенштейна рекурсивный    |\n\
| 4. Расстояние Дамерау-Левенштейна с кэшированием |\n\
| 0. Выход                                         |\n\
----------------------------------------------------\n\
\nВыберите пункт меню: \
"

def input_menu():
    menu = input(menu_msg)

    if menu.isnumeric() and 0 <= int(menu) <= 4:
        menu = int(menu)
    else:
        menu = -1
        print("\nНекорректный ввод. Ождается натуральное число 0-4.")
        
    return menu

def calc_dist(algorithm):
    str_1 = input("\nВведите первую строку: ")
    str_2 = input("Введите вторую строку: ")

    result = algorithm(str_1, str_2)

    print("\nРасстояние = ", result)

def main():
    menu = -1

    while menu != 0:
        menu = input_menu()

        if menu == 1:
            calc_dist(Levenshtein_dist) 
        elif menu == 2:
            calc_dist(Damerau_Levenshtein_dist)
        elif menu == 3:   
            calc_dist(Damerau_Levenshtein_dist_recurs)
        elif menu == 4:       
            calc_dist(Damerau_Levenshtein_dist_recurs_cache)
        
            
if __name__ == "__main__": 
    main()