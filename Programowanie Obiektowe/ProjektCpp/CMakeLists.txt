cmake_minimum_required(VERSION 4.2)
project(ProjektCpp)

set(CMAKE_CXX_STANDARD 20)

add_executable(ProjektCpp World/main/main.cpp
        World/World/World.cpp
        World/World/World.h
        World/Organizms/Organizm/Organizm.cpp
        World/Organizms/Organizm/Organizm.h
        World/Organizms/Plants/Plant/Plant.cpp
        World/Organizms/Plants/Plant/Plant.h
        World/Organizms/Animals/Animal/Animal.cpp
        World/Organizms/Animals/Animal/Animal.h
        World/Organizms/Plants/milkweed/Milkweed.cpp
        World/Organizms/Plants/milkweed/Milkweed.h
        World/Organizms/Plants/NightshadeBerries/NightshadeBerries.cpp
        World/Organizms/Plants/NightshadeBerries/NightshadeBerries.h
        World/Organizms/Organizm/Organizm.h
        World/Organizms/Plants/Guarana/Guarana.cpp
        World/Organizms/Plants/Guarana/Guarana.h
        World/Organizms/Plants/Grass/Grass.cpp
        World/Organizms/Plants/Grass/Grass.h
        World/Organizms/Animals/Wolf/Wolf.cpp
        World/Organizms/Animals/Wolf/Wolf.h
        World/Organizms/Animals/Turtle/Turtle.cpp
        World/Organizms/Animals/Turtle/Turtle.h
        World/Organizms/Animals/Fox/Fox.cpp
        World/Organizms/Animals/Fox/Fox.h
        World/Organizms/Animals/Sheep/Sheep.cpp
        World/Organizms/Animals/Sheep/Sheep.h
        World/Organizms/Animals/Antylope/Antylope.cpp
        World/Organizms/Animals/Antylope/Antylope.h
        World/Organizms/Animals/Human/Human.cpp
        World/Organizms/Animals/Human/Human.h
        "World/Organizms/Plants/Sosnowski hogweed/SosnowskiHogweed.cpp"
        "World/Organizms/Plants/Sosnowski hogweed/SosnowskiHogweed.h")
