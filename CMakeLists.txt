cmake_minimum_required(VERSION 3.20)

project(clack
  VERSION 0.0.1
  DESCRIPTION "Mechanical keyboard sound simulator"
  LANGUAGES C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Threads REQUIRED)

add_executable(clack
  src/main.c
  src/audio.c
  src/input_device.c)

target_include_directories(clack
  PRIVATE
    ${PROJECT_SOURCE_DIR}/include)

target_include_directories(clack
  SYSTEM PRIVATE
    ${PROJECT_SOURCE_DIR}/third_party)

target_compile_features(clack PRIVATE c_std_17)
target_compile_options(clack PRIVATE -Wall -Wextra -Wpedantic)

target_link_libraries(clack
  PRIVATE
    Threads::Threads
    m
    ${CMAKE_DL_LIBS})

include(GNUInstallDirs)

target_compile_definitions(clack
  PRIVATE
    CLACK_DATA_DIR="${CMAKE_INSTALL_FULL_DATADIR}/clack/assets")

configure_file(
    ${PROJECT_SOURCE_DIR}/systemd/clack.service.in
    ${PROJECT_BINARY_DIR}/clack.service
    @ONLY)

install(FILES ${PROJECT_BINARY_DIR}/clack.service
    DESTINATION /lib/systemd/user)

install(TARGETS clack
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

install(DIRECTORY ${PROJECT_SOURCE_DIR}/assets
  DESTINATION ${CMAKE_INSTALL_DATADIR}/clack)

set(CPACK_GENERATOR "RPM")
set(CPACK_PACKAGE_NAME "${PROJECT_NAME}")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "${PROJECT_DESCRIPTION}")
set(CPACK_RPM_PACKAGE_LICENSE "MIT")
set(CPACK_PACKAGING_INSTALL_PREFIX "/usr")
include(CPack)
