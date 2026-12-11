cmake_minimum_required(VERSION 3.16)

project(atm VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

add_subdirectory(src/domain)
add_subdirectory(src/factories)
add_subdirectory(src/services)
add_subdirectory(src/security)
add_subdirectory(src/ui)

add_executable(atm_app
    src/main.cpp
)

target_link_libraries(atm_app PRIVATE atm_ui Qt6::Widgets)

include(CTest)
# if (BUILD_TESTING)
    add_subdirectory(tests)
# endif()