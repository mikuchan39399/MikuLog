#include "Util.h"

#ifdef _WIN32
    #include <direct.h> // for _mkdir
    #define MKDIR(path) _mkdir(path)
#else
    #include <sys/stat.h> // for mkdir
    #define MKDIR(path) mkdir(path, 0777)
#endif

size_t mikulog::util::Date::getTime(void)   
{
    return static_cast<size_t>(time(nullptr));
}

bool mikulog::util::File::exists(const std::string& path_name)
{
    struct stat st;
    if(stat(path_name.c_str(), &st) < 0)
    {
        return false;
    }
    else return true;
}

std::string mikulog::util::File::getPath(const std::string& path_name)
{
    //找最后一个斜杠以区分目录和文件名
    size_t pos = path_name.find_last_of("/\\");
    if(pos == std::string::npos)
    {   //找不到斜杠就是纯文件名，返回本目录
        return static_cast<std::string>(".");
    }
    else
    {
        return path_name.substr(0, pos + 1);
    }
}

void mikulog::util::File::createDirectory(std::string path_name)
{
    if (path_name.empty()) 
    {
        return;
    }
    //移除尾部斜杠的预处理, 保证斜杠前全都是父级目录
    if (path_name.length() > 1 && (path_name.back() == '/' || path_name.back() == '\\')) 
    {
        // 检查 Windows 根目录，如 "C:\"
        if (path_name.length() > 3 || path_name[1] != ':') 
        {
            path_name.pop_back();
        }
    }
    if (exists(path_name)) 
    {
        return;
    }
    //pos -- 查找目标位置
    //idx -- 查找的起始位置
    size_t pos = 0, idx = 0;
    // 对于绝对路径
    if (path_name[0] == '/' || path_name[0] == '\\') 
    {
        idx = 1; //跳过根目录
    } 
    else if (path_name.length() > 2 && path_name[1] == ':') 
    {
        idx = 3; // 跳过盘符，例如"C:\"
    }
    while ((pos = path_name.find_first_of("/\\", idx)) != std::string::npos)
    {
        std::string parent_dir = path_name.substr(0, pos);
        if (!exists(parent_dir))
        {
            MKDIR(parent_dir.c_str());
        }
        idx = pos + 1;
    }
    //所有父级目录都已存在, 创建目标目录本身
    MKDIR(path_name.c_str());
}