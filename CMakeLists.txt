cmake_minimum_required(VERSION 3.20)

project(clack
  VERSION 0.0.1
  DESCRIPTION "Mechanical keyboard sound simulator"
  LANGUAGES C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Threads REQUIRED)

add_executable(clack
  src/clack.c
  src/audio.c)

target_compile_features(clack PRIVATE c_std_17)

target_include_directories(clack
  PRIVATE
    ${PROJECT_SOURCE_DIR}/third_party
    ${PROJECT_SOURCE_DIR}/include)

target_link_libraries(clack
  PRIVATE
    Threads::Threads
    m
    ${CMAKE_DL_LIBS})

include(GNUInstallDirs)

target_compile_definitions(clack
  PRIVATE
    CLACK_DATA_DIR="${CMAKE_INSTALL_FULL_DATADIR}/clack/assets")

install(TARGETS clack
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

install(DIRECTORY ${PROJECT_SOURCE_DIR}/assets
  DESTINATION ${CMAKE_INSTALL_DATADIR})
