cmake_minimum_required(VERSION 3.27)
project(task-infotecs VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)

option(BUILD_LINUX "Build for Linux" OFF)
option(BUILD_WINDOWS "Build for Windows" OFF)

add_library(mylib SHARED src/task/lib.cpp)
target_include_directories(
    mylib PUBLIC
    ${CMAKE_SOURCE_DIR}/include/task
    ${CMAKE_SOURCE_DIR}/include/custom
)

if(BUILD_LINUX)
    target_include_directories(
        mylib PRIVATE
        ${CMAKE_SOURCE_DIR}/include/custom/linux
    )

    add_executable(program1 src/task/linux/program1.cpp)
    target_include_directories(
        program1 PRIVATE
        ${CMAKE_SOURCE_DIR}/include/custom/linux
    )
    target_link_libraries(program1 mylib)

    add_executable(program2 src/task/linux/program2.cpp)
    target_include_directories(
        program2 PRIVATE
        ${CMAKE_SOURCE_DIR}/include/custom/linux
    )
    target_link_libraries(program2 mylib)
elseif(BUILD_WINDOWS)
    target_include_directories(
        mylib PRIVATE
        ${CMAKE_SOURCE_DIR}/include/custom/windows
    )

    add_executable(program1 src/task/windows/program1.cpp)
    target_include_directories(
        program1 PRIVATE
        ${CMAKE_SOURCE_DIR}/include/custom/windows
    )
    target_link_libraries(program1 mylib ws2_32)

    add_executable(program2 src/task/windows/program2.cpp)
    target_include_directories(
        program2 PRIVATE
        ${CMAKE_SOURCE_DIR}/include/custom/windows
    )
    target_link_libraries(program2 mylib ws2_32)
else()
    message(FATAL_ERROR "Specify -DBUILD_LINUX=ON or -DBUILD_WINDOWS=ON")
endif()
