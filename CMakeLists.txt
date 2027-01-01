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

add_library(triangulation STATIC triangulation/Contour.cpp triangulation/Nuage.cpp triangulation/Triangulation.cpp)

# client C++ du serveur de dessin Java
add_library(affichage STATIC affichage/SocketPerso.cpp)
if (WIN32)
    target_link_libraries(affichage ws2_32) # sockets de Windows
endif ()

# dessine le musee, le graphe et les gardiens
add_executable(galerie main.cpp)
target_link_libraries(galerie triangulation affichage)

# compare les 4 algorithmes et ecrit resultats.csv
add_executable(lanceExperiences lanceExperiences.cpp)
target_link_libraries(lanceExperiences triangulation)

add_executable(testGraphe testGraphe.cpp)

add_executable(testTriangulation testTriangulation.cpp)
target_link_libraries(testTriangulation triangulation)

# dessine la figure 1 du sujet
add_executable(demoAffichage affichage/demoAffichage.cpp)
target_link_libraries(demoAffichage affichage)
