cmake_minimum_required(VERSION 3.10)
project(mrpc)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# protobuf
find_package(Protobuf REQUIRED)



# 源文件
file(GLOB SRC
    ${PROJECT_SOURCE_DIR}/src/*.cc
)

# 可执行文件
add_executable(mrpc ${SRC})

# 头文件
target_include_directories(mrpc PRIVATE
    ${PROJECT_SOURCE_DIR}/src/include
    /root/muduo
    ${Protobuf_INCLUDE_DIRS}
)

# 库路径
target_link_directories(mrpc PRIVATE
    /root/build/release-cpp11/lib
)

# 链接库
target_link_libraries(mrpc
    protobuf::libprotobuf
    muduo_net
    muduo_base
    pthread
)