#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include <fstream>
#include <thread>
#include <mutex>
#include <queue>
#include <vector>
#include <atomic>
#include <filesystem>

struct Ingredient {
    std::string name;
    std::string unit;
    double quantity;
};

struct Times {
    std::chrono::high_resolution_clock::time_point time_created;
    std::chrono::high_resolution_clock::time_point time_terminated;
    
    std::vector<std::chrono::high_resolution_clock::time_point> time_queue_push;
    std::vector<std::chrono::high_resolution_clock::time_point> time_start;
    std::vector<std::chrono::high_resolution_clock::time_point> time_end;

};

struct Recepie {
    std::string url;
    std::string title;
    std::vector<Ingredient> ingredients;
    std::vector<std::string> steps;
    std::string image_url;
};

struct Task {
    int id;
    Recepie recepie;
    Times times;
    std::string path;
    std::string raw_text;
};

class MtxQueue {
private:
    std::queue<Task> queue;
    std::mutex mtx;

public:
    void push(Task& item) {
        std::lock_guard<std::mutex> lock(mtx);
        queue.push(item);
        item.times.time_queue_push.push_back(std::chrono::high_resolution_clock::now());
    }

    bool pop(Task& item) {
        std::lock_guard<std::mutex> lock(mtx);
        if (!queue.empty()) {
            item = queue.front();
            queue.pop();
            return true;
        }
        else
            return false;
    }
};

void TaskCreateThread(const std::string& path, MtxQueue& outputQueue);
void RawReadThread(MtxQueue& inputQueue, MtxQueue& outputQueue);
void ExtractDataThread(MtxQueue& inputQueue, MtxQueue& outputQueue);
void WriteDataThread(MtxQueue& inputQueue, MtxQueue& outputQueue);
void TaskLogThread(MtxQueue& inputQueue);

template <typename ClockType>
long toMillisecs(std::chrono::time_point<ClockType> time);
