#pragma once

#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <future>
#include <condition_variable>
#include <functional>
#include <queue>

class ThreadPool
{
private:
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> jobs;
    std::mutex mtx;
    std::condition_variable cv;
    bool stop = false;

public:
    ThreadPool(std::size_t countWorkers);
    void enqueue(std::function<void()> job);

    template<typename T>
    std::future<T> enqueue(std::function<T()> job)
    {
        auto task = std::make_shared<std::packaged_task<T()>>(job);

        std::future<T> result = task->get_future();

        {
            std::lock_guard<std::mutex> lock(mtx);
 
            jobs.push([task]() { (*task)(); });
        }

        cv.notify_one();
        return result;
    }

    ~ThreadPool();
};
