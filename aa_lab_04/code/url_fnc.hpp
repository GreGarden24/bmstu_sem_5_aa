#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include <curl/curl.h>
#include <fstream>
#include <thread>
#include <mutex>
#include <unordered_set>
#include <queue>
#include <vector>
#include <atomic>


// Функция для сохранения содержимого страницы в файл
void save_to_file(const std::string& content, int page_number);

// Функция обратного вызова для libcurl для записи данных в строку
size_t write_callback(char *ptr, size_t size, size_t nmemb, void *userdata);

// Функция для загрузки страницы по ссылке
std::string download_page(const std::string& url);

// Функция для обработки страницы (скачивание, сохранение и поиск новых ссылок)
void process_page(const std::string& url, int max_pages, bool silent = false);

// Функция для последовательной загрузки страниц
void sequential_download(const std::string& start_url, int max_pages, bool silent = false);

// Функция для потока обработки
void thread_func(std::vector<std::atomic<bool>>& threads_done, std::mutex& links_mutex, std::queue<std::string>& link_queue, std::atomic<int>& pages_downloaded, std::unordered_set<std::string>& visited_links, int max_pages, int thd_n, bool silent);

// Функция для параллельной загрузки страниц
void parallel_download(const std::string& start_url, int max_pages, int thread_count, bool silent = false);
