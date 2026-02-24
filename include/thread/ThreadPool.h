#pragma once
/*
 * @Description: 线程池
 * @Author: zzy
 * @Date: 2024-11-21 10:25:03
 * @LastEditTime: 2024-11-21 10:25:03
 */
#include "Sigleton.h"
#include "thread_pool.hpp"
#include <iostream>
#include <memory>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <future>
#include <vector>
#include <queue>
#include <stdexcept>
#include <atomic>

namespace ThreadPool
{
    using ThreadPool = tp::ThreadPool;

    class ThreadPoolManager
    {
    public:
        /**
         * 构造函数，初始化线程池。
         * 
         * @param threads 线程池中的线程数，默认为系统硬件并发数。
         */
        ThreadPoolManager(size_t threads = std::thread::hardware_concurrency())
            : current_thread_count(threads)
        {
            tp::ThreadPoolOptions options;
            options.setThreadCount(threads);
            pool = std::make_unique<ThreadPool>(options);
        }

        /**
         * 禁用拷贝构造函数。
         */
        ThreadPoolManager(const ThreadPoolManager &) = delete;

        /**
         * 禁用拷贝赋值运算符。
         */
        ThreadPoolManager &operator=(const ThreadPoolManager &) = delete;

        /**
         * 移动构造函数，允许移动线程池管理器。
         * 
         * @param other 要移动的线程池管理器。
         */
        ThreadPoolManager(ThreadPoolManager &&other) noexcept
            : pool(std::move(other.pool)),
              running_tasks(other.running_tasks.load()),
              queued_tasks(other.queued_tasks.load()),
              current_thread_count(other.current_thread_count)
        {
            other.running_tasks.store(0);
            other.queued_tasks.store(0);
            other.current_thread_count = 0;
        }

        /**
         * 移动赋值运算符，允许移动线程池管理器。
         * 
         * @param other 要移动的线程池管理器。
         * @return 返回当前对象的引用。
         */
        ThreadPoolManager &operator=(ThreadPoolManager &&other) noexcept
        {
            if (this != &other)
            {
                pool = std::move(other.pool);
                running_tasks.store(other.running_tasks.load());
                queued_tasks.store(other.queued_tasks.load());
                current_thread_count = other.current_thread_count;

                other.running_tasks.store(0);
                other.queued_tasks.store(0);
                other.current_thread_count = 0;
            }
            return *this;
        }

        /**
         * 提交任务到线程池。
         * 
         * @param f 要执行的任务函数。
         * @param args 传递给任务函数的参数。
         * @throws std::runtime_error 如果任务提交失败。
         */
        template <class F, class... Args>
        void submit(F &&f, Args &&...args)
        {
            auto task = std::bind(std::forward<F>(f), std::forward<Args>(args)...);
            auto wrapped_task = [task, this]()
            {
                task();
                onTaskCompleted();
            };
            std::function<void()> func = wrapped_task;

            if (!pool->tryPost(func))
            {
                throw std::runtime_error("Failed to post task to thread pool");
            }
            ++queued_tasks;
            ++running_tasks;
        }

        /**
         * 获取线程池中的线程数。
         * 
         * @return 当前线程数。
         */
        size_t getThreadCount() const
        {
            return current_thread_count;
        }

        /**
         * 获取正在运行的任务数。
         * 
         * @return 当前正在运行的任务数。
         */
        size_t getRunningTaskCount() const
        {
            return running_tasks.load();
        }

        /**
         * 获取排队等待的任务数。
         * 
         * @return 当前排队等待的任务数。
         */
        size_t getQueuedTaskCount() const
        {
            return queued_tasks.load();
        }

        /**
         * 设置线程池中的线程数。
         * 
         * @param threads 新的线程数。
         * @throws std::invalid_argument 如果线程数为零。
         */
        void setThreadCount(size_t threads)
        {
            if (threads == 0)
            {
                throw std::invalid_argument("Thread count cannot be zero");
            }
            if (current_thread_count != threads)
            {
                stop();
                tp::ThreadPoolOptions options;
                options.setThreadCount(threads);
                pool = std::make_unique<ThreadPool>(options);
                current_thread_count = threads;
            }
        }

        /**
         * 停止线程池。
         */
        void stop()
        {
            if (pool)
            {
                pool.reset();
                running_tasks.store(0);
                queued_tasks.store(0);
            }
        }

        /**
         * 重启线程池。
         * 
         * @param threads 新的线程数，默认为系统硬件并发数。
         */
        void restart(size_t threads = std::thread::hardware_concurrency())
        {
            stop();
            tp::ThreadPoolOptions options;
            options.setThreadCount(threads);
            pool = std::make_unique<ThreadPool>(options);
            current_thread_count = threads;
        }

    private:
        std::unique_ptr<ThreadPool> pool;  // 线程池对象
        std::atomic<size_t> running_tasks = 0;  // 当前正在运行的任务数
        std::atomic<size_t> queued_tasks = 0;  // 当前排队等待的任务数
        size_t current_thread_count = 0;  // 当前线程数

        /**
         * 任务完成时的回调函数，更新任务计数。
         */
        void onTaskCompleted()
        {
            --running_tasks;
            --queued_tasks;
            // std::cout << "Task completed. Running tasks: " << running_tasks.load() << ", Queued tasks: " << queued_tasks.load() << std::endl;
        }
    };
}

#define ThreadPoolInstance Sigleton<ThreadPool::ThreadPoolManager>::Instance()