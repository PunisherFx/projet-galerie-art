cmake_minimum_required(VERSION 3.16)
project(galerie CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

include_directories(outils graphe triangulation couverture affichage)

add_executable(galerie main.cpp
        graphe/Sommet.h
        graphe/Graphe.h
        graphe/Arc.h
        triangulation/Nuage.cpp
        triangulation/Nuage.h
        triangulation/Contour.cpp
        triangulation/Contour.h
        graphe/Face.h
        graphe/BRep.h
        triangulation/Triangulation.cpp
        triangulation/Triangulation.h
)
add_executable(testGraphe testGraphe.cpp)
add_executable(testTriangulation
        testTriangulation.cpp
        triangulation/Nuage.cpp
        triangulation/Nuage.h
        triangulation/Contour.cpp
        triangulation/Contour.h
        triangulation/Triangulation.cpp
        triangulation/Triangulation.h
)
