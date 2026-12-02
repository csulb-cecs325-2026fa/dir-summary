cmake_minimum_required(VERSION 3.22)
project(dirsummary LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_executable(dirsummary src/main.cpp src/support.cpp src/sha256.cpp)
target_include_directories(dirsummary PRIVATE include)
target_link_libraries(dirsummary PRIVATE Threads::Threads)

add_custom_target(copy_dirsummary_sample
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/sample"
        "$<TARGET_FILE_DIR:dirsummary>/sample"
    COMMENT "Copying sample folder next to dirsummary"
    VERBATIM
)
add_dependencies(dirsummary copy_dirsummary_sample)
