cmake_minimum_required(VERSION 3.16)

project(AreaPerimeterTool LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(AreaPerimeterTool
    main.cpp
    Ship.cpp
    Ship.h
    ShipManager.cpp
    ShipManager.h
)

if(WIN32 AND MINGW)
    target_compile_options(AreaPerimeterTool PRIVATE -finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

if(MSVC)
    target_compile_options(AreaPerimeterTool PRIVATE /utf-8)
endif()
