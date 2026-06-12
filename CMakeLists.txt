
cmake_minimum_required(VERSION 3.0)
project(mprpc)

# 设置编译模式,可以进行debug模式
set(CMAKE_BUILD_TYPE "Debug")

# 配置最终的可执行文件输出路径
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)
# 配置库文件输出路径
set(LIBRARY_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/lib)

# 设置项目编译头文件搜索路径
include_directories(${PROJECT_SOURCE_DIR}/src/include)
include_directories(${PROJECT_SOURCE_DIR}/example)
# 设置项目库文件搜索路径
link_directories(${PROJECT_SOURCE_DIR}/lib)

# src包含了mprpc框架的示例代码
add_subdirectory(src)
# example包含了mprpc框架使用的示例代码
add_subdirectory(example)
