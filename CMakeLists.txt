cmake_minimum_required(VERSION 3.16)
project(galerie CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

include_directories(outils graphe triangulation couverture affichage experiences)

add_library(simplexe STATIC couverture/Simplexe.cpp)

add_executable(galerie main.cpp)
target_link_libraries(galerie PRIVATE simplexe)

add_executable(testGraphe testGraphe.cpp)
target_link_libraries(testGraphe PRIVATE simplexe)

add_executable(testTriangulation
        testTriangulation.cpp
        triangulation/Nuage.cpp
        triangulation/Contour.cpp
        triangulation/Triangulation.cpp
)

add_subdirectory(affichage)
