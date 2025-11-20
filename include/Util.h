#pragma once
#include <iostream>
#include <string>
#include <ctime>

/**
 * 获取系统时间
 * 判断文件是否存在
 * 获取文件的所在目录路径
 * 创建目录
 */


/**
 * @brief 这里是 Miku 的专属日志工具 mikulog
 * @author Miku_daisuki
 * @date   2025-11-02  
 */
namespace mikulog
{
    namespace util
    {
        /**
         * @brief 一个获取和处理时间的工具类
         */
        class Date
        {
            public:
                /**
                 * @brief 获取当前的系统时间戳
                 * @return 返回一个size_t类型的时间戳, 通常是自纪元以来的秒数
                 */
                static size_t getTime(void);
        }; 

        /**
         * @brief 一个文件工具类
         */
        class File
        {
            public:
                /**
                 * @brief 检查指定路径的文件或目录是否存在
                 * @param path_name 文件的完整路径
                 * @return 返回布尔值
                 */
                static bool exists(const std::string& path_name);

                /**
                 * @brief 从一个完整的文件路径中提取它所在的目录路径
                 * @param path_name 包含文件名在内的完整文件路径
                 * @return 提取出的目录路径
                 */
                static std::string getPath(const std::string& path_name);

                /**
                 * @brief 根据一个路径创建所有所需的目录
                 * @param path_name 需要被创建的目录的完整路径
                 * @note 如果目标路径已存在则不会创建
                 */
                static void createDirectory(std::string path_name);
        };
    }
}