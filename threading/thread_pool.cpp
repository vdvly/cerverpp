#include "thread_pool.hpp"
#include "../utils/logger.hpp"

ThreadPool::ThreadPool(size_t numThreads)
{
    m_workers.reserve(numThreads);

    for (size_t i = 0; i < numThreads; ++i)
    {
        m_workers.emplace_back(&ThreadPool::workerThread, this);
    }

    Logger::getInstance().debug("ThreadPool created with " + std::to_string(numThreads) + " threads");
}

ThreadPool::~ThreadPool()
{
    shutdown();
}

void ThreadPool::shutdown()
{
    {
        std::unique_lock<std::mutex> lock(m_queueMutex);
        if (m_stop)
        {
            return;
        }
        m_stop = true;
    }

    m_condition.notify_all();

    for (std::thread &worker : m_workers)
    {
        if (worker.joinable())
        {
            worker.join();
        }
    }

    Logger::getInstance().debug("ThreadPool shutdown complete");
}

void ThreadPool::workerThread()
{
    while (true)
    {
        std::function<void()> task;

        {
            std::unique_lock<std::mutex> lock(m_queueMutex);

            m_condition.wait(lock, [this]()
                             { return m_stop || !m_tasks.empty(); });

            if (m_stop && m_tasks.empty())
            {
                return;
            }

            task = std::move(m_tasks.front());
            m_tasks.pop();
        }

        try
        {
            task();
        }
        catch (const std::exception &e)
        {
            Logger::getInstance().error("Task exception: " + std::string(e.what()));
        }
    }
}

size_t ThreadPool::size() const
{
    return m_workers.size();
}

size_t ThreadPool::queueSize() const
{
    std::unique_lock<std::mutex> lock(m_queueMutex);
    return m_tasks.size();
}
