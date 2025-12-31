cmake_minimum_required(VERSION 3.10)

# 项目名称和语言
project(Tiny_Gen VERSION 1.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 添加源文件
file(GLOB SOURCES "src/*.cpp")

# 添加可执行文件
add_executable(tiny_gen WIN32 ${SOURCES})

# 添加头文件目录
target_include_directories(tiny_gen PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# 设置编译选项
if(MSVC)
    target_compile_options(tiny_gen PRIVATE /W4)
else()
    target_compile_options(tiny_gen PRIVATE -Wall -Wextra -pedantic)
    # 添加静态链接选项解决链接器问题
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++")
endif()

# 链接Windows库
target_link_libraries(tiny_gen comdlg32)

# 设置编译选项
if(MSVC)
    target_compile_options(tiny_gen PRIVATE /W4)
else()
    target_compile_options(tiny_gen PRIVATE -Wall -Wextra -pedantic)
    # 添加静态链接选项解决链接器问题
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static-libgcc -static-libstdc++")
endif()

# 安装目标
install(TARGETS tiny_gen DESTINATION bin)

# 添加测试
enable_testing()

# 添加测试目录
add_subdirectory(test)