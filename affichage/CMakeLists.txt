# client C++ du serveur de dessin Java
add_library(affichage STATIC SocketPerso.cpp)
if (WIN32)
    target_link_libraries(affichage ws2_32) # sockets de Windows
endif ()

add_executable(demoAffichage demoAffichage.cpp)
target_link_libraries(demoAffichage affichage)
add_subdirectory(affichage)
