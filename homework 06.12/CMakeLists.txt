cmake_minimum_required(VERSION 3.16)
project(homework_3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab_journal lab_journal.cpp)
add_executable(pair_journals pair_journals.cpp)
add_executable(draft draft.cpp)
add_executable(requests requests.cpp)
add_executable(printer printer.cpp)
