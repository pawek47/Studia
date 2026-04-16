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
        Test/Gracz.cpp
        Test/Gracz.h
        World/Organizms/Organizm/Organizm.h)
