#include "Library.h"
#include <utility> 

Library::Library() : size(0), array(nullptr) {
    std::cout << "Library() - Konstruktor domyslny\n";
}

Library::Library(std::size_t s) : size(s), array(s > 0 ? new Book[s] : nullptr) {
    std::cout << "Library(size_t) - Konstruktor alokujacy\n";
}

Library::Library(std::initializer_list<Book> list) : size(list.size()), array(new Book[list.size()]) {
    std::cout << "Library(initializer_list) - Konstruktor\n";
    std::size_t i = 0;
    for (const auto& book : list) {
        array[i++] = book; 
    }
}

Library::Library(const Library& other) : size(other.size), array(other.size > 0 ? new Book[other.size] : nullptr) {
    std::cout << "Library(const Library&) - Konstruktor kopiujacy\n";
    for (std::size_t i = 0; i < size; ++i) {
        array[i] = other.array[i];
    }
}

Library::Library(Library&& other) noexcept : size(other.size), array(other.array) {
    std::cout << "Library(Library&&) - Konstruktor przenoszacy\n";
    other.size = 0;
    other.array = nullptr;
}

Library& Library::operator=(const Library& other) {
    std::cout << "Library::operator=(const Library&) - Kopiujacy operator przypisania\n";
    if (this != &other) {
        Library tmp(other);
        std::swap(size, tmp.size); 
        std::swap(array, tmp.array);
    } 
    return *this;
}

Library& Library::operator=(Library&& other) noexcept {
    std::cout << "Library::operator=(Library&&) - Przenoszacy operator przypisania\n";
    if (this != &other) {
        delete[] array; 

        size = other.size;
        array = other.array;

        other.size = 0;
        other.array = nullptr;
    }
    return *this;
}

Library::~Library() {
    std::cout << "~Library() - Destruktor (usuwanie tablicy o rozmiarze " << size << ")\n";
    delete[] array;
}

Book& Library::operator[](std::size_t index) {
    return array[index];
}

const Book& Library::operator[](std::size_t index) const {
    return array[index];
}

std::ostream& operator<<(std::ostream& os, const Library& lib) {
    os << "=== Zawartosc Biblioteki (Rozmiar: " << lib.size << ") ===\n";
    for (std::size_t i = 0; i < lib.size; ++i) {
        os << "[" << i << "] " << lib.array[i] << "\n";
    }
    return os;
}