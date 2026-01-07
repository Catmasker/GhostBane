cmake_minimum_required(VERSION 4.0)
project(GhostBane)

set(CMAKE_CXX_STANDARD 20)

# 修复 MinGW 汇编器不支持 -gdwarf-5 的问题
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND MINGW)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -gdwarf-2")
endif()

# 添加 include 目录
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
# 添加 lib 目录
link_directories(${CMAKE_CURRENT_SOURCE_DIR}/lib)

add_executable(GhostBane main.cpp Individual.h Individual.cpp Game.cpp Game.h Window.cpp
                         Window.h Resource.cpp Resource.h Bubble.cpp Bubble.h)

target_link_libraries(GhostBane raylib opengl32 gdi32 winmm)

# 复制sounds文件夹到构建目录
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/sounds
        DESTINATION ${CMAKE_CURRENT_BINARY_DIR}
        FILES_MATCHING PATTERN "*.wav" PATTERN "*.mp3")