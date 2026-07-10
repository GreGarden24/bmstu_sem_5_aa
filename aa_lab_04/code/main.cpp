#include "url_fnc.hpp"

void show_menu() {
    std::cout << "1. Последовательное скачивание\n \
                \r2. Параллельное скачивание\n     \
                \rВыберите пункт меню: ";
}

int main() {
    curl_global_init(CURL_GLOBAL_DEFAULT);

    std::string start_url;
    std::string input;
    int max_pages = 0;
    int choice = 0;
    int thread_count = 1;

    while (true) {
        std::cout << "Вставьте URL-ссылку начальной страницы: ";
        std::cin >> start_url;
        if (start_url != "https://vkusnye-recepty.ru" && start_url != "vkusnye-recepty.ru") std::cout << "Некорректный ввод! Ссылка должна быть на страницу vkusnye-recepty.ru." << std::endl;
        else break;
    }

    while (true) {
        std::cout << "Введите максимальное допустимое количество страниц для сохранения: ";
        std::cin >> input;

        max_pages = atoi(input.c_str());
        if (max_pages <= 0) std::cout << "Некорректный ввод! Значение должно быть положительным." << std::endl;
        else break;
    }

    while(1) {
        show_menu();
        std::cin >> input;
        choice = atoi(input.c_str());

        if (choice < 1 || choice > 2) {
            std::cout << "Некорректный ввод! Значение должно быть от 1 до 3." << std::endl;
            continue;
        }

        switch (choice) {
        case 1:
            sequential_download(start_url, max_pages);
            break;
        case 2:
            while (true) {
                std::cout << "Введите количество потоков обработки: ";
                std::cin >> input;
                
                thread_count = atoi(input.c_str());
                if (thread_count <= 0) std::cout << "Некорректный ввод! Значение должно быть положительным." << std::endl; 
                else break;
            }
            parallel_download(start_url, max_pages, thread_count);
            break;
        }
    }

    curl_global_cleanup();
    return 0;
}

