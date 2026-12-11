add_library(atm_ui STATIC
    MainWindow.hpp
    MainWindow.cpp
    JsonStorage.hpp
    JsonStorage.cpp
)

set_target_properties(atm_ui PROPERTIES AUTOMOC ON)

target_include_directories(atm_ui PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(atm_ui
    PUBLIC atm_domain atm_security atm_services Qt6::Widgets
)
