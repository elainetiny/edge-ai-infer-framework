#include "thread_pool.h"
#include<iostream>
#include<chrono>
#include<thread>
#include<vector>
#include<functional>

int main() {
    ThreadPool pool(4);
    std::vector<std::future<int>> results;
    auto start = std::chrono::steady_clock::now();
    for(int i = 0; i < 100; ++i) {
        results.emplace_back(
            pool.submit([i] {
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
                return i * i;
            })
        );
    }
    int sum = 0;
    for(auto& result : results) {
        sum += result.get();
    }

    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Sum: " << sum << "\n";
    std::cout << "Time: " << duration.count() << "ms\n";
    std::cout << "Expected serial time:  1000ms, actual:    " << duration.count() 
    << "ms, speedup: "    << 1000.0 / duration.count() << "x\n";
    return 0;
}