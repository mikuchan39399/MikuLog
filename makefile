# 编译器
CXX = g++

# 编译选项
# 注意：你用了 -std=c++23，确保你的 g++ 版本足够新（GCC 13+）
CXXFLAGS = -std=c++23 -Wall -g

# 头文件目录
INCLUDES = -Iinclude

# 源文件
# 修改点：不仅包含 src 下的库文件，还要包含 example 下的测试文件(main函数在这里)
SRCS = $(wildcard src/*.cc) bench/bench.cc

# 目标文件 (根据源文件自动生成 .o 文件名)
# 这会自动生成 src/Buffer.o, example/example.o 等
OBJS = $(SRCS:.cc=.o)

# 最终生成的可执行文件名
TARGET = run_test

# --- 规则 ---

# 默认规则：生成最终目标文件
all: $(TARGET)

# 链接规则：将所有 .o 文件链接成可执行文件
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# 编译规则：将每个 .cc 文件编译成 .o 文件
# $@ 代表目标文件 (如 src/Util.o)
# $< 代表第一个依赖文件 (如 src/Util.cc)
%.o: %.cc
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# 清理规则：删除生成的文件
clean:
	rm -f $(OBJS) $(TARGET)

# 运行规则：先编译，然后执行
run: all
	./$(TARGET)

# 声明 clean 和 run 为伪目标
.PHONY: all clean run
