#pragma once
#include "Book.h"
#include <iostream>
#include <initializer_list>

class Library {
private:
    std::size_t size;
    Book* array; 

public:
    Library(); 
    Library(std::size_t s); 
    Library(std::initializer_list<Book> list); 

    Library(const Library& other);
    Library(Library&& other) noexcept;                  
    Library& operator=(const Library& other);           
    Library& operator=(Library&& other) noexcept;
    ~Library();                                         

    Book& operator[](std::size_t index);               
    const Book& operator[](std::size_t index) const;  

    friend std::ostream& operator<<(std::ostream& os, const Library& lib);
};