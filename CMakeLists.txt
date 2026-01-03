cmake_minimum_required(VERSION 3.23)

project(Exchange LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(Exchange)

target_sources(Exchange
  PRIVATE
    src/main.cxx
    src/Order.cxx
    src/OrderBook.cxx
)

target_include_directories(Exchange PRIVATE ${PROJECT_SOURCE_DIR}/include)

target_compile_options(Exchange PRIVATE -Wall -Wextra -pedantic -Werror)
