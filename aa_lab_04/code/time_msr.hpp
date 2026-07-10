#pragma once

#include <chrono>
#include <string>
#include <queue>

void clear_queue(std::queue<std::string>& queue);
void measure_time_parallel(const std::string& url, int max_pages, int thread_count, int iterations);
void measure_time_sequential(const std::string& url, int max_pages, int iterations);