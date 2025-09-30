cmake_minimum_required(VERSION 3.5)

project(Hero_and_Dragons LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable Qt code generation
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# ---- Find Qt ----
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# ---- Sources ----
set(SOURCES
        main.cpp
        mainwindow.cpp
        game.cpp
        hero.cpp
        dragon.cpp
        enemy.cpp
        specificdragons.cpp
        Attacker.cpp
)

set(HEADERS
        mainwindow.h
        game.h
        hero.h
        dragon.h
        enemy.h
        specificdragons.h
        Attacker.h
)

set(UIS
        mainwindow.ui
)

set(RESOURCES
        resources.qrc
        mainwindow.h
)

# ---- Target ----
add_executable(${PROJECT_NAME}
        ${SOURCES}
        ${HEADERS}
        ${UIS}
        ${RESOURCES}
)

target_link_libraries(${PROJECT_NAME}
        PRIVATE Qt6::Widgets
)
