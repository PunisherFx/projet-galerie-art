cmake_minimum_required(VERSION 3.16)
project(galerie CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include_directories(outils graphe triangulation couverture affichage)

include_directories(${CMAKE_SOURCE_DIR})

add_executable(galerie main.cpp)
add_executable(testGraphe testGraphe.cpp)
