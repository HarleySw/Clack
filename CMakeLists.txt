cmake_minimum_required(VERSION 3.20)

project(Clack
  VERSION 0.0.1
  DESCRIPTION "Machanical keyboard sound simulator"
  LANGUAGES C)

add_executable(Clack
  src/main.c)

target_compile_features(Clack PRIVATE c_std_17)

target_include_directories(Clack
  PRIVATE
    ${PROJECT_SOURCE_DIR}/src)
