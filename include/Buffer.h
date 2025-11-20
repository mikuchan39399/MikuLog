#pragma once
#include <vector>
#include <Util.h>

namespace mikulog
{
    #define DEFAULT_BUFFER_SIZE (100 * 1024)
    #define THRESHOLD_BUFFER_SIZE (1024 * 1024)
    #define INCREMENT_BUFFER_SIZE (1024 * 1024)
    class Buffer
    {
        public:
            Buffer() 
            : 
            buffer_(DEFAULT_BUFFER_SIZE), 
            reader_idx_(0), 
            writer_idx_(0)
            {}
            /**
             * @brief 向缓冲区写入数据
             * @param data c风格字符串
             * @param 数据长度
             */
            void push(const char* data, size_t len);
            /**
             * @brief 返回可读指针位置
             * @return const char* 指针
             */
            const char* peek();
            /**
             * @brief 获得可读数据的长度
             */
            size_t readAbleSize();
            /**
             * @brief 获得可写数据的长度
             */
            size_t writeAbleSize();
            /**
             * @brief 重置读写位置, 初始化缓冲区
             */
            void reset();
            /**
             * @brief 交换操作
             */
            void swap(Buffer& buffer);
            /**
             * @brief 判断缓冲区是否为空
             */
            bool empty();
            
            /**
             * @brief 向后偏移缓冲区读指针
             * @param len 偏移大小
             */
            void moveReader(size_t len);
        private:
            /**
             * @brief 确保拥有足够空间, 动态扩容
             * @param 下一步操作需要写入的数据大小
             */
            void ensureEnoughSize_(size_t len);

            /**
             * @brief 向后偏移缓冲区写指针
             * @param len 偏移大小
             */
            void moveWriter_(size_t len);
        private:
            std::vector<char> buffer_; //缓冲区本体
            size_t reader_idx_; //可读数据起始下标
            size_t writer_idx_; //可写数据起始下标
    };
}