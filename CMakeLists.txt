cmake_minimum_required(VERSION 3.16)
project(galerie CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

include_directories(outils graphe triangulation couverture affichage experiences)
add_executable(galerie main.cpp
        graphe/Sommet.h
        graphe/Graphe.h
        graphe/Arc.h
        experiences/Nuage.h)
add_executable(testGraphe testGraphe.cpp)
add_library(simplexe STATIC couverture/Simplexe.cpp)
target_link_libraries(galerie PRIVATE simplexe)
target_link_libraries(testGraphe PRIVATE simplexe)
add_subdirectory(affichage)