cmake_minimum_required(VERSION 3.28.3)
project(Graph_Coloring_DA)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(Graph_Coloring_DA
        src/main.cpp
        lib/Graph.h
        lib/MutablePriorityQueue.h
        src/Builder.cpp
        src/Builder.h
        src/Parser.cpp
        src/Parser.h
        src/Menu.cpp
        src/Menu.h
        src/Runner.cpp
        src/Runner.h
        lib/Data.h
        lib/Data.cpp
        lib/UFDS.h
        lib/UFDS.cpp
        src/Outputter.h
        src/Outputter.cpp
        )

# Make headers discoverable for both compiler and clangd/IntelliSense.
target_include_directories(Graph_Coloring_DA PRIVATE
        ${PROJECT_SOURCE_DIR}/src
        ${PROJECT_SOURCE_DIR}/lib
)
