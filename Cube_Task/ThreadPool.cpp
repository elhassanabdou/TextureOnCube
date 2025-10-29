#include "ThreadPool.h"

ThreadPool::ThreadPool(std::size_t countWorkers)
{
    for (std::size_t i = 0; i < countWorkers; ++i)
    {
        workers.emplace_back([this] {
            while (true)
            {
                std::function<void()> job;
                {
                    std::unique_lock<std::mutex> lock(mtx);
                    cv.wait(lock, [this] { return stop || !jobs.empty(); });

                    if (stop && jobs.empty())
                        return;

                    job = std::move(jobs.front());
                    jobs.pop();
                }

                job();
            }
            });
    }
}

void ThreadPool::enqueue(std::function<void()> job)
{
    {
        std::lock_guard<std::mutex> lock(mtx);
        jobs.push(std::move(job));
    }
    cv.notify_one();
}

ThreadPool::~ThreadPool()
{
    {
        std::lock_guard<std::mutex> lock(mtx);
        stop = true;
    }
    cv.notify_all();

    for (auto& worker : workers)
    {
        if (worker.joinable())
            worker.join();
    }
}
