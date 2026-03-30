#pragma once
#include <iostream>
#include <string>

class Book {
private:
    std::string author;
    std::string title;

public:
    Book();
    Book(const std::string& a, const std::string& t);
    Book(std::string&& a, std::string&& t);
    const std::string& getAuthor() const;
    const std::string& getTitle() const;
    void setAuthor(const std::string& a);
    void setTitle(const std::string& t);
    void setAuthor(std::string&& a);
    void setTitle(std::string&& t);
    Book(const Book& other);
    Book(Book&& other) noexcept;
    Book& operator=(const Book& other);
    Book& operator=(Book&& other) noexcept;
    friend std::ostream& operator<<(std::ostream& os, const Book& book) {
        os << "['" << book.title << "' autorstwa: " << book.author << "]";
        return os;
    }
};