
cmake_minimum_required(VERSION 3.16)
project(galerie CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})

# Release par defaut : les temps mesures n'ont de sens qu'avec les optimisations
if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif ()

# Windows : les .exe marchent aussi sur un PC ou MinGW n'est pas installe
if (MINGW)
    add_link_options(-static)
endif ()

include_directories(outils graphe triangulation couverture affichage experiences)

add_executable(galerie main.cpp
        graphe/Sommet.h
        graphe/Graphe.h
        graphe/Arc.h
        experiences/Nuage.h
        triangulation/Nuage.cpp
        triangulation/Contour.cpp
        triangulation/Triangulation.cpp
)

add_executable(testGraphe testGraphe.cpp)

add_library(simplexe STATIC couverture/Simplexe.cpp)

target_link_libraries(galerie PRIVATE simplexe)
target_link_libraries(testGraphe PRIVATE simplexe)

add_executable(testTriangulation
        testTriangulation.cpp
        triangulation/Nuage.cpp
        triangulation/Contour.cpp
        triangulation/Triangulation.cpp
        graphe/Face.h
        graphe/BRep.h
        triangulation/Nuage.h
        triangulation/Contour.h
        triangulation/Triangulation.h
)
add_subdirectory(affichage)
target_link_libraries(galerie PRIVATE affichage)

# compare les algorithmes et ecrit resultats.csv
add_executable(lanceExperiences
        lanceExperiences.cpp
        triangulation/Nuage.cpp
        triangulation/Contour.cpp
        triangulation/Triangulation.cpp
)
target_link_libraries(lanceExperiences PRIVATE simplexe)

