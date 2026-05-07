#include "thread_pool.h"
#include <iostream>

ThreadPool::ThreadPool(size_t num_threads) {
    workers_.reserve(num_threads);
    for (size_t i = 0; i < num_threads; ++i) {
        workers_.emplace_back([this, i] {
            std::cout << "[ThreadPool] Worker " << i << "statrted\n";
            worker_loop();
            std::cout << "[ThreadPool] Worker " << i << "stopped\n";
        });
    }
 }

ThreadPool::~ThreadPool() {
    {
        std::unique_lock<std::mutex> lock(queue_mutex_);
        stop_ = true;
    }
    condition_.notify_all(); // wake up all workers
    for(auto& worker : workers_) {
        if(worker.joinable()) {
            worker.join();
        }
    }
}

void ThreadPool::worker_loop() {
    while (true) {
        std::function<void()> task;
        {
            std::unique_lock<std::mutex> lock(queue_mutex_);
            //等待条件：有任务 或 停止；
            condition_.wait(lock, [this] {
                return !tasks_.empty() || stop_;
            });
            if(stop_ && tasks_.empty()) {
                return;  //停止且无任务，退出
            }
            task = std::move(tasks_.front());
            tasks_.pop();
            active_count_++;
        }
        task(); //执行任务
        active_count_--;
    }
}