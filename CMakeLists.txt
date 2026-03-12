cmake_minimum_required(VERSION 3.10.0)
project(SDL_project VERSION 0.1.0 LANGUAGES C CXX)

option(ENABLE_CXX "Build with C++ support" ON)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# NOTE: If ENABLE_CXX is OFF, this project will be built with a small C-based entrypoint
# that only requires a C compiler. The game logic and existing C++ sources are not used
# in that mode.
if(ENABLE_CXX)
    set(SRC_FILES
        src/main.cpp
    )
    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
else()
    set(SRC_FILES
        src/main.c
    )
endif()

# 包含目录
include_directories(
    ${CMAKE_SOURCE_DIR}/include
)

# 链接库路径
link_directories(${CMAKE_SOURCE_DIR}/lib)

# 可执行文件
add_executable(SDL_project WIN32 ${SRC_FILES})

if(MINGW OR CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    # 1. 基础静态链接标志
    # 2. -Wl,--push-state 和 --pop-state 确保只有 pthread 是强制静态的
    # 3. 显式添加 -lpthread
    set_target_properties(SDL_project PROPERTIES LINK_FLAGS 
        "-static-libgcc -static-libstdc++ -Wl,--push-state,-Bstatic -lpthread -Wl,--pop-state")
endif()

# 链接库
target_link_libraries(SDL_project
    SDL3
    SDL3_image
    SDL3_mixer
    SDL3_ttf
)

# 拷贝库文件
file(COPY ${PROJECT_SOURCE_DIR}/lib/SDL3.dll DESTINATION ${PROJECT_BINARY_DIR})
file(COPY ${PROJECT_SOURCE_DIR}/lib/SDL3_image.dll DESTINATION ${PROJECT_BINARY_DIR})
file(COPY ${PROJECT_SOURCE_DIR}/lib/SDL3_mixer.dll DESTINATION ${PROJECT_BINARY_DIR})
file(COPY ${PROJECT_SOURCE_DIR}/lib/SDL3_ttf.dll DESTINATION ${PROJECT_BINARY_DIR})