#include "thr_fnc.hpp"

int main() {
    std::string path;

    while (true) {
        std::cout << "Введите путь к файлам html: ";
        std::cin >> path;

        if (! std::filesystem::exists(path) || ! std::filesystem::is_directory(path))
            std::cout << "Не удалось открыть директорию или она не существует." << std::endl;
        else break;
    }

    MtxQueue RawQueue, ExtractQueue, WriteQueue, LogQueue;
    std::vector<std::thread> threads;

    threads.emplace_back(TaskCreateThread, std::ref(path), std::ref(RawQueue));
    threads.emplace_back(RawReadThread, std::ref(RawQueue), std::ref(ExtractQueue));
    threads.emplace_back(ExtractDataThread, std::ref(ExtractQueue), std::ref(WriteQueue));
    threads.emplace_back(WriteDataThread, std::ref(WriteQueue), std::ref(LogQueue));
    threads.emplace_back(TaskLogThread, std::ref(LogQueue));

    for (auto& t : threads)
        if (t.joinable())
            t.join();

    return 0;
}

