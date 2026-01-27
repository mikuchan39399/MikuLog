#pragma once
#include "Buffer.h"
#include <mutex>
#include <condition_variable>
#include <functional>
#include <memory>
#include <atomic>
#include <thread>

namespace mikulog
{
    using Functor = std::function<void(Buffer&)>;
    enum class AsyncType
    {
        ASYNC_SAFE,  //安全状态，缓冲区满则阻塞
        ASYNC_UNSAFE //无限扩容，用于测试
    };
    class AsyncLooper
    {
        public:
            using ptr = std::shared_ptr<AsyncLooper>;
            AsyncLooper(const Functor& cb, AsyncType type = AsyncType::ASYNC_SAFE);
            ~AsyncLooper() { stop(); }
            /**
             * @brief 停止异步工作器
             */
            void stop();
            /**
             * @brief 生产者放入数据
             */
            void push(const char* data, size_t len);
        private:
            /**
             * @brief 线程入口函数
             */
            void threadEntry_(); 
        private:
            /**
             * @brief 这个回调函数决定上层怎么处理生产者缓冲区中数据怎么处理
             * @note 必须给这个参数
             */
            Functor callback_;
        private:
            AsyncType looper_type_; 
            std::atomic<bool> stop_; //异步工作器是否停止
            Buffer pro_buf_; //生产缓冲区
            Buffer con_buf_; //消费缓冲区
            std::mutex mutex_;
            std::condition_variable cond_pro_; //生产者条件变量
            std::condition_variable cond_con_; //消费者条件变量
            std::thread thread_; //异步工作器对应的工作线程
    };
}