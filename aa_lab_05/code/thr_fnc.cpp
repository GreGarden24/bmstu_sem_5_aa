#include "thr_fnc.hpp"

std::vector<std::atomic<bool>> threads_done(5);
std::atomic<int> success = 0;
std::atomic<int> failure = 0;

void TaskCreateThread(const std::string& path, MtxQueue& outputQueue) {

    static int taskID = 0;
    for (const auto& file : std::filesystem::directory_iterator(path)) {
        auto start = std::chrono::high_resolution_clock::now();
        if (file.is_regular_file() && file.path().extension() == ".html") {
            Task newTask;
            newTask.times.time_created = std::chrono::high_resolution_clock::now();
            newTask.id = taskID++;
            newTask.path = file.path().string();
            newTask.times.time_start.push_back(start);
            newTask.times.time_end.push_back(std::chrono::high_resolution_clock::now());
            newTask.times.time_queue_push.push_back(std::chrono::high_resolution_clock::now());
            outputQueue.push(newTask);
            // std::cout << "Задача создана для файла: " << newTask.path << std::endl;
        }
    }
    threads_done[0] = true;
}

void RawReadThread(MtxQueue& inputQueue, MtxQueue& outputQueue) {

    while (true) {
        Task task;
        if (! inputQueue.pop(task)) {
            // std::cout << "Очередь чтения пуста."  << std::endl;
            if (threads_done[0] == true)
                break;
            continue;
        }
        auto start = std::chrono::high_resolution_clock::now();

        std::ifstream file(task.path);
        if (!file.is_open()) {
            std::cout << "Не удалось открыть файл: "  << task.path << std::endl;
            continue;
        }

        std::string fileText, line;
        while (std::getline(file, line)) {
            fileText += line + '\n';
        }
        task.raw_text = fileText;

        file.close();
        task.times.time_start.push_back(start);
        task.times.time_end.push_back(std::chrono::high_resolution_clock::now());
    
        task.times.time_queue_push.push_back(std::chrono::high_resolution_clock::now());
        outputQueue.push(task);
        
        // std::cout << "Файл прочитан: " << task.path << std::endl;
    }
    threads_done[1] = true;
}

void ExtractDataThread(MtxQueue& inputQueue, MtxQueue& outputQueue) {
    while (true) {
        Task task;
        if (! inputQueue.pop(task)) {
            // std::cout << "Очередь вычитки пуста."  << std::endl;
            if (threads_done[1] == true)
                break;
            continue;
        }
        auto start = std::chrono::high_resolution_clock::now();

        std::string& rawText = task.raw_text;
        Recepie& recepie = task.recepie;

        size_t pos, end_pos, end_read;
        size_t left, right;
        std::string buf;

        if ((pos = rawText.find("<link rel=\"canonical\" href=")) == std::string::npos) {
            std::cout << "Невозможно найти ссылку рецепта из файла " << task.path << std::endl;
            recepie.url = "Без ссылки";
        }
        else {
            pos += 28;
            end_pos = rawText.find("\" />", pos);
            buf = rawText.substr(pos, end_pos - pos);
            recepie.url = buf;
            // std::cout << "Страница рецепта: " << buf << std::endl;
        }
        
        if ((pos = rawText.find("<title>")) == std::string::npos) {
            std::cout << "Невозможно найти название рецепта из файла " << task.path << std::endl;
            recepie.title = "Без названия";
        }
        else {
            pos += 7;
            end_pos = rawText.find(" |", pos);
            buf = rawText.substr(pos, end_pos - pos);
            recepie.title = buf;
            // std::cout << "Название рецепта: " << buf << std::endl;
        }


        if ((pos = rawText.find("<meta property=\"og:image\" content=\"")) == std::string::npos) {
            std::cout << "Невозможно найти ссылку фотографии рецепта из файла " << task.path << std::endl;
            recepie.image_url = "Без ссылки";
        }
        else {
            pos += 35;
            end_pos = rawText.find("\"/>", pos);
            buf = rawText.substr(pos, end_pos - pos);
            recepie.image_url = buf;
            // std::cout << "Страница фотографии рецепта: " << buf << std::endl;
        }

        bool isError = false;
        if ((pos = rawText.find("<ul class=\"detailed_ingredients no_dots\">")) == std::string::npos) {
            std::cout << "Невозможно найти ингредиенты рецепта из файла " << task.path << ". \nВозможно, на странице несколько рецептов или ингредиенты оформлены неправильно - пропуск."  << std::endl;
            isError = true;
        }
        else {
            pos += 41;
            end_read = rawText.find("</ul>", pos);
            end_pos = pos;
            while (end_pos + 6 < end_read) {
                Ingredient newIngr;
                pos = rawText.find("\">", end_pos);
                end_pos = rawText.find("</li>", pos);
                pos += 2;
                buf = rawText.substr(pos, end_pos - pos);


                left = buf.find_first_not_of(" ");
                right = buf.find_first_of(" ", left);
                while (buf[right + 1] != ' ') right = buf.find_first_of(" ", right + 1);
                newIngr.name = buf.substr(left, right - left);
                
                if (buf.find("По вкусу") != std::string::npos) {
                    newIngr.unit = "По вкусу";
                    newIngr.quantity = 0;
                }
                else {
                    left = buf.find_first_not_of(" ", right);
                    right = buf.find_first_of(" ", left);
                    std::string quantity = buf.substr(left, right - left);

                    if (quantity.find('/') != std::string::npos) newIngr.quantity = stod(quantity.substr(0, 1)) / stod(quantity.substr(2, 1));
                    else if (quantity.find(',') != std::string::npos) newIngr.quantity = stod(quantity.substr(0, 1) + "." + quantity.substr(2, 1));
                    else newIngr.quantity = stod(quantity);

                    left = buf.find_first_not_of(" ", right);
                    right = buf.find_first_of(" ", left);
                    while (buf[right + 1] != ' ') right = buf.find_first_of(" ", right + 1);
                    newIngr.unit = buf.substr(left, right - left);
                }
                // std::cout << newIngr.name << " " << newIngr.quantity << " " << newIngr.unit << std::endl;
                recepie.ingredients.push_back(newIngr);    
            }
            // std::cout << "Ингредиенты рецепта успешно считаны." << std::endl;
        }

        if (isError || (pos = rawText.find("</div></div>")) == std::string::npos) {
            if (! isError) std::cout << "Невозможно найти шаги рецепта из файла " << task.path << std::endl;
        }
        else {
            end_read = rawText.find("</center></p>", pos);
            if (end_read == std::string::npos) end_read = rawText.find("<p style=\"text-align:right;\">", pos);
            end_pos = pos;
            do {
                pos = rawText.find("<p>", end_pos);
                end_pos = rawText.find("</p>", pos);
                pos += 3;
                buf = rawText.substr(pos, end_pos - pos);
                if (end_pos > end_read) buf = buf.substr(0, end_read - pos);

                if (buf.find("img") == std::string::npos && buf.find("Ваш электронный адрес не будет опубликован.") == std::string::npos 
                    && buf.find("Углеводы") == std::string::npos && buf.find("Пищевая ценность") == std::string::npos) {

                    left = buf.find_first_not_of(" ");
                    right = buf.find_last_not_of(" ");
                    buf = buf.substr(left, right - left + 1);

                    if (buf.length() > 10) recepie.steps.push_back(buf);
                }      
            } while (end_pos < end_read);
            // std::cout << "Шаги рецепта успешно считаны." << std::endl;
        }

        if (isError) failure++;
        else success++;

        task.times.time_start.push_back(start);
        task.times.time_end.push_back(std::chrono::high_resolution_clock::now());

        task.times.time_queue_push.push_back(std::chrono::high_resolution_clock::now());
        outputQueue.push(task);
        
        // std::cout << "Информация о рецепте " << task.path << " считана." << std::endl;
    }

    std::cout << "Succeed - " << success << std::endl;
    std::cout << "Failed - " << failure << std::endl;
    threads_done[2] = true;
}

void WriteDataThread(MtxQueue& inputQueue, MtxQueue& outputQueue) {

    std::ofstream outFile("./output/recepies.json");
    if (! outFile.is_open()) {
        std::cout << "Не удалось открыть json-файл для записи рецептов." << std::endl;
        threads_done[3] = true;
        return;
    }
    
    outFile << "[\n";
    bool isFirst = true;
    while (true) {
        Task task;
        
        if (! inputQueue.pop(task)) {
            // std::cout << "Очередь записи пуста."  << std::endl;
            if (threads_done[2] == true)
                break;
            continue;
        }
        auto start = std::chrono::high_resolution_clock::now();

        if (isFirst) isFirst = false;
        else outFile << ",\n";

        std::string jsonStr = "{\n";
        jsonStr += "  \"id\": " + std::to_string(task.id) + ",\n";
        jsonStr += "  \"issue_id\": 9199,\n";
        jsonStr += "  \"url\": \"" + task.recepie.url + "\",\n";
        jsonStr += "  \"title\": \"" + task.recepie.title + "\",\n";

        jsonStr += "  \"ingredients\": [\n";
        for (size_t i = 0; i < task.recepie.ingredients.size(); ++i) {
            const Ingredient& ingredient = task.recepie.ingredients[i];
            jsonStr += "    {\n";
            jsonStr += "      \"name\": \"" + ingredient.name + "\",\n";
            jsonStr += "      \"unit\": \"" + ingredient.unit + "\",\n";
            jsonStr += "      \"quantity\": " + std::to_string(ingredient.quantity) + "\n";
            jsonStr += "    }";
            if (i < task.recepie.ingredients.size() - 1) jsonStr += ",";
            jsonStr += "\n";
        }
        jsonStr += "  ],\n";

        jsonStr += "  \"steps\": [\n";
        for (size_t i = 0; i < task.recepie.steps.size(); ++i) {
            jsonStr += "    \"" + task.recepie.steps[i] + "\"";
            if (i < task.recepie.steps.size() - 1) jsonStr += ",";
            jsonStr += "\n";
        }
        jsonStr += "  ],\n";

        jsonStr += "  \"image_url\": \"" + task.recepie.image_url + "\"\n";
        jsonStr += "}";

        if (outFile.is_open()) outFile << jsonStr;
        else std::cout << "Json-файл рецептов закрыт для записи." << std::endl;

        task.times.time_start.push_back(start);
        task.times.time_end.push_back(std::chrono::high_resolution_clock::now());

        task.times.time_queue_push.push_back(std::chrono::high_resolution_clock::now());
        outputQueue.push(task);
        
    }
    outFile << "\n]";

    // std::cout << "Json-файл рецептов создан и записан." << std::endl;
    if (outFile.is_open()) outFile.close();
    threads_done[3] = true;
}

void TaskLogThread(MtxQueue& inputQueue) {
    std::ofstream outFile("./output/recepies.log");
    if (! outFile.is_open()) {
        std::cout << "Не удалось открыть log-файл для логирования." << std::endl;
        threads_done[4] = true;
        return;
    }

    double totalLifetime = 0.0;
    std::vector<double> totalQueueWaitTimes(4, 0.0);
    std::vector<double> totalProcessingTimes(5, 0.0);
    int taskCount = 0;
    
    while (true) {
        Task task;
        
        if (! inputQueue.pop(task)) {
            // std::cout << "Очередь логирования пуста."  << std::endl;
            if (threads_done[3] == true)
                break;
            continue;
        }
        auto start = std::chrono::high_resolution_clock::now();
        task.times.time_start.push_back(start);

        taskCount++;

        auto timeCreated = task.times.time_created;

        outFile << toMillisecs(task.times.time_start[0]) << " start_create " << task.id << std::endl;
        outFile << toMillisecs(timeCreated) << " task_created " << task.id << std::endl;
        outFile << toMillisecs(task.times.time_queue_push[0]) << " push_queue_read " << task.id << std::endl;

        outFile << toMillisecs(task.times.time_start[1]) << " start_read " << task.id << std::endl;
        outFile << toMillisecs(task.times.time_queue_push[1]) << " push_queue_extract " << task.id << std::endl;
        outFile << toMillisecs(task.times.time_start[2]) << " start_extract " << task.id << std::endl;
        outFile << toMillisecs(task.times.time_queue_push[2]) << " push_queue_write " << task.id << std::endl;
        outFile << toMillisecs(task.times.time_start[3]) << " start_write " << task.id << std::endl;
        outFile << toMillisecs(task.times.time_queue_push[3]) << " push_queue_log " << task.id << std::endl;
        outFile << toMillisecs(start) << " start_log " << task.id << std::endl;


        for (size_t i = 0; i < 4; ++i)
            totalQueueWaitTimes[i] += std::chrono::duration_cast<std::chrono::microseconds>(task.times.time_start[i + 1] - task.times.time_queue_push[i]).count();

        for (size_t i = 0; i < 4; ++i)
            totalProcessingTimes[i] += std::chrono::duration_cast<std::chrono::microseconds>(task.times.time_end[i] - task.times.time_start[i]).count();
            
        auto timeTerminated = task.times.time_terminated = std::chrono::high_resolution_clock::now();
        auto lifetime = std::chrono::duration_cast<std::chrono::microseconds>(timeTerminated - timeCreated).count();
        totalLifetime += lifetime;
        outFile << toMillisecs(timeTerminated) << " task_terminated " << task.id << std::endl;
        totalProcessingTimes[4] += std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::high_resolution_clock::now() - task.times.time_start[4]).count();
    }

    // std::cout << "Log-файл логирования создан и записан." << std::endl;
    if (outFile.is_open()) outFile.close();

    if (taskCount > 0) {
        std::cout << "Среднее время существования задачи: " << std::fixed << (totalLifetime / taskCount) << " мкс" << std::endl;
        std::cout << "Среднее время ожидания в очереди чтения: " << std::fixed << (totalQueueWaitTimes[0] / taskCount) << " мкс" << std::endl;
        std::cout << "Среднее время ожидания в очереди вычитки: " << std::fixed << (totalQueueWaitTimes[1] / taskCount) << " мкс" << std::endl;
        std::cout << "Среднее время ожидания в очереди записи: " << std::fixed << (totalQueueWaitTimes[2] / taskCount) << " мкс" << std::endl;
        std::cout << "Среднее время ожидания в очереди логирования: " << std::fixed << (totalQueueWaitTimes[3] / taskCount) << " мкс" << std::endl;
        std::cout << "Среднее время обработки на стадии создания задачи: " << std::fixed << (totalProcessingTimes[0] / taskCount) << " мкс" << std::endl;
        std::cout << "Среднее время обработки на стадии чтения файла: " << std::fixed << (totalProcessingTimes[1] / taskCount) << " мкс" << std::endl;
        std::cout << "Среднее время обработки на стадии вычитки текста: " << std::fixed << (totalProcessingTimes[2] / taskCount) << " мкс" << std::endl;
        std::cout << "Среднее время обработки на стадии записи в файл: " << std::fixed << (totalProcessingTimes[3] / taskCount) << " мкс" << std::endl;
        std::cout << "Среднее время обработки на стадии логирования: " << std::fixed << (totalProcessingTimes[4] / taskCount) << " мкс" << std::endl;
    }

    threads_done[4] = true;
}

template <typename ClockType>
long toMillisecs(std::chrono::time_point<ClockType> time) {
    return std::chrono::duration_cast<std::chrono::milliseconds>(time.time_since_epoch()).count();
}