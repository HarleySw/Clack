cmake_minimum_required(VERSION 3.20)

project(clack
  VERSION 0.0.1
  DESCRIPTION "Machanical keyboard sound simulator"
  LANGUAGES C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Threads REQUIRED)

add_executable(clack
  src/clack.c
  src/audio.c)

target_compile_features(clack PRIVATE c_std_17)

target_include_directories(clack
  PRIVATE
    ${PROJECT_SOURCE_DIR}/third_party/miniaudio)

target_link_libraries(clack
  PRIVATE
    Threads::Threads
    m
    ${CMAKE_DL_LIBS})

file(COPY ${PROJECT_SOURCE_DIR}/assets
  DESTINATION ${PROJECT_BINARY_DIR})
