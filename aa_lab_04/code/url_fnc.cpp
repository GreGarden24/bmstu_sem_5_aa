#include "url_fnc.hpp"


// Функция для сохранения содержимого страницы в файл
void save_to_file(const std::string& content, int page_number) {
    std::ofstream file("./output/page_" + std::to_string(page_number) + ".html");
    if (file.is_open()) {
        file << content;
        file.close();
    }
}

// Функция обратного вызова для libcurl для записи данных в строку
size_t write_callback(char *ptr, size_t size, size_t nmemb, void *userdata) {
    size_t realsize = size * nmemb;
    static_cast<std::string*>(userdata)->append(ptr, realsize);
    return realsize;
}

// Функция для загрузки страницы по ссылке
std::string download_page(const std::string& url) {
    CURL* curl = curl_easy_init();
    std::string content;
    char* content_type = nullptr;

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &content);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

        CURLcode res = curl_easy_perform(curl);

        if (res == CURLE_OK) {
            curl_easy_getinfo(curl, CURLINFO_CONTENT_TYPE, &content_type);

            if (content_type) {
                std::string type_str(content_type);
                
                if (type_str.find("text/html") == std::string::npos) {
                    // std::cout << "Пропущена не HTML-страница: " << type_str << std::endl;
                    content.clear();
                }
            }
        }
        // else {
        //     std::cout << "Ошибка доступа: " << curl_easy_strerror(res) << std::endl;
        // }

        curl_easy_cleanup(curl);
    }
    
    return content;
}

// Функция для обработки страницы (скачивание, сохранение и поиск новых ссылок)
void process_page(std::mutex& links_mutex, std::queue<std::string>& link_queue, std::atomic<int>& pages_downloaded, std::unordered_set<std::string>& visited_links, const std::string& url, int max_pages, bool silent) {
    std::vector<std::string> recepies_category = {"pervoe/", "vtoroe/", "vypechka/", "dessert/", 
                                                  "zakuski/", "kashi/", "napitki/", "salaty/", 
                                                  "sousy/", "zagotovki/", "blyuda-iz-myasa/", "blyuda-iz-ryby/"};
    std::string content = download_page(url);
    if (!content.empty()) {
        int current_page = ++pages_downloaded;
        if (current_page > max_pages) return;

        if (!silent) {
            save_to_file(content, current_page);
            // std::cout << "Страница " << current_page << " скачана: " << url << std::endl;
        }
                
        size_t pos = 0;
        while ((pos = content.find("href=\"", pos)) != std::string::npos) {
            pos += 6;
            size_t end_pos = content.find("\"", pos);
            if (end_pos != std::string::npos) {
                std::string new_link = content.substr(pos, end_pos - pos);
                bool is_recepie = false;

                for (auto& c : recepies_category)
                    if (new_link.find(c) != std::string::npos) {
                        is_recepie = true;
                        break;
                    }
                if (!is_recepie) continue;

                std::lock_guard<std::mutex> lock(links_mutex);
                if (!new_link.empty() && static_cast<int>(visited_links.size()) < max_pages && visited_links.find(new_link) == visited_links.end()) {
                    link_queue.push(new_link);
                    visited_links.insert(new_link);
                }
            }
        }
    }
}

// Функция для последовательной загрузки страниц
void sequential_download(const std::string& start_url, int max_pages, bool silent) {
    std::unordered_set<std::string> visited_links;
    std::queue<std::string> link_queue;
    std::atomic<int> pages_downloaded(0);
    std::mutex links_mutex;

    link_queue.push(start_url);
    visited_links.insert(start_url);
    std::string url;

    while (!link_queue.empty() && pages_downloaded < max_pages) {
        url = link_queue.front();
        link_queue.pop();
        process_page(links_mutex, link_queue, pages_downloaded, visited_links, url, max_pages, silent);
    }
}

// Функция для потока обработки
void thread_func(std::vector<std::atomic<bool>>& threads_done, std::mutex& links_mutex, std::queue<std::string>& link_queue, std::atomic<int>& pages_downloaded, std::unordered_set<std::string>& visited_links, int max_pages, int thd_n, bool silent) {
    std::string url;
    while (pages_downloaded < max_pages) {
        {
            std::lock_guard<std::mutex> lock(links_mutex);
            if (link_queue.empty()) {
                threads_done[thd_n] = true;
                continue;
            }
            threads_done[thd_n] = false;
            url = link_queue.front();
            link_queue.pop();
        }
        
        process_page(links_mutex, link_queue, pages_downloaded, visited_links, url, max_pages, silent);
    }
    threads_done[thd_n] = true;
}

// Функция для параллельной загрузки страниц
void parallel_download(const std::string& start_url, int max_pages, int thread_count, bool silent) {
    std::mutex links_mutex;
    std::unordered_set<std::string> visited_links;
    std::queue<std::string> link_queue;
    std::atomic<int> pages_downloaded(0);

    link_queue.push(start_url);
    visited_links.insert(start_url);

    std::vector<std::thread> threads;
    std::vector<std::atomic<bool>> threads_done(thread_count);

    for (auto& d : threads_done)
        d = false;

    for (int i = 0; i < thread_count; ++i) {
        threads.emplace_back(thread_func, std::ref(threads_done), std::ref(links_mutex), std::ref(link_queue), std::ref(pages_downloaded), std::ref(visited_links), max_pages, i, silent);
    }

    bool all_done = false;
    while (!all_done) {
        all_done = true;
        std::lock_guard<std::mutex> lock(links_mutex);
        for (auto& d : threads_done) {
            if (!d) {
                all_done = false;
                break;
            }
        }
    }

    for (auto& t : threads)
        if (t.joinable())
            t.join();
}