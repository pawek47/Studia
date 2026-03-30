#include <iostream>
#include <utility>
#include "Book.h"
#include "Library.h"

int main() {
    std::cout << "--- 1. TWORZENIE BIBLIOTEKI Z LISTY ---\n";
    Library lib1 = {
        {"Stanislaw Lem", "Solaris"},
        {"J.R.R. Tolkien", "Hobbit"},
        {"Dmitry Glukhovsky", "Metro 2033"}
    };

    std::cout << "\nWypisanie lib1:\n" << lib1;

    std::cout << "\n--- 2. KOPIOWANIE BIBLIOTEKI ---\n";
    Library lib2 = lib1; 
    lib2[1] = Book("George Orwell", "1984"); 

    std::cout << "\nWypisanie lib2 (zmodyfikowana kopia):\n" << lib2;

    std::cout << "\n--- 3. PRZENOSZENIE BIBLIOTEKI ---\n";
    Library lib3;
    lib3 = std::move(lib1); 

    std::cout << "\nWypisanie lib3 (posiada dane z lib1):\n" << lib3;

    std::cout << "\nWypisanie lib1 (okradziona):\n" << lib1;

    std::cout << "\n--- KONIEC PROGRAMU (DESTRUKTORY) ---\n";
    return 0;
}