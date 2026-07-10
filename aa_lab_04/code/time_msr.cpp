#include "time_msr.hpp"
#include "url_fnc.hpp"

// Функция для замера времени параллельной загрузки
void measure_time_parallel(const std::string& url, int max_pages, int thread_count, int iterations) {
    std::chrono::duration<double> total_time(0);

    for (int i = 0; i < iterations; ++i) {
        std::cout << "\r\t" << i + 1 << " / " << iterations << std::flush;
        auto start = std::chrono::high_resolution_clock::now();
        
        parallel_download(url, max_pages, thread_count, true);
        
        auto end = std::chrono::high_resolution_clock::now();
        total_time += end - start;
    }

    double average_time = total_time.count() / iterations;
    std::cout << "\r\tСреднее время выполнения для " << thread_count << " дополнительных потоков: " << average_time << " секунд" << std::endl;
}

// Функция для замера времени последовательной загрузки
void measure_time_sequential(const std::string& url, int max_pages, int iterations) {
    std::chrono::duration<double> total_time(0);

    for (int i = 0; i < iterations; ++i) {
        std::cout << "\r\t" << i + 1 << " / " << iterations << std::flush;
        auto start = std::chrono::high_resolution_clock::now();
        
        sequential_download(url, max_pages, true);
        
        auto end = std::chrono::high_resolution_clock::now();
        total_time += end - start;
        
    }

    double average_time = total_time.count() / iterations;
    std::cout << "\r\tСреднее время выполнения для последовательного выполнения: " << average_time << " секунд" << std::endl;
}

int main() {
    curl_global_init(CURL_GLOBAL_DEFAULT);

    std::string start_url = "https://vkusnye-recepty.ru";
    int iterations = 10;

    std::vector<int> pages_counts = {1, 3, 6, 9, 12, 15};
    std::vector<int> thread_counts = {0, 1, 2, 4, 8, 16};

    for (auto s : pages_counts) {
        std::cout << "Измерение времени для " << s << " страниц:" << std::endl;
        for (auto t : thread_counts) {
            if (t == 0) measure_time_sequential(start_url, s, iterations);
            else measure_time_parallel(start_url, s, t, iterations);
        }
    }
    
    curl_global_cleanup();
    return 0;
}