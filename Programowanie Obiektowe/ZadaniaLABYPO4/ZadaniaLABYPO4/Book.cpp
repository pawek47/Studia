#include "Book.h"
#include <utility> // dla std::move

// Zauważ przedrostki Book:: przed każdą nazwą funkcji!

Book::Book() : author(""), title("") {
    std::cout << "Book() - Konstruktor bezparametrowy\n";
}

Book::Book(const std::string& a, const std::string& t) : author(a), title(t) {
    std::cout << "Book(const string&, const string&) - L-referencje\n";
}

Book::Book(std::string&& a, std::string&& t) : author(std::move(a)), title(std::move(t)) {
    std::cout << "Book(string&&, string&&) - R-referencje\n";
}

const std::string& Book::getAuthor() const {
    return author;
}

const std::string& Book::getTitle() const {
    return title;
}

void Book::setAuthor(const std::string& a) {
    author = a;
}

void Book::setTitle(const std::string& t) {
    title = t;
}

void Book::setAuthor(std::string&& a) {
    author = std::move(a);
}

void Book::setTitle(std::string&& t) {
    title = std::move(t);
}

Book::Book(const Book& other) : author(other.author), title(other.title) {
    std::cout << "Book(const Book&) - Konstruktor kopiujacy\n";
}

Book::Book(Book&& other) noexcept : author(std::move(other.author)), title(std::move(other.title)) {
    std::cout << "Book(Book&&) - Konstruktor przenoszacy\n";
}

Book& Book::operator=(const Book& other) {
    std::cout << "operator=(const Book&) - Kopiujacy operator przypisania\n";
    if (this != &other) {
        author = other.author;
        title = other.title;
    }
    return *this;
}

Book& Book::operator=(Book&& other) noexcept {
    std::cout << "operator=(Book&&) - Przenoszacy operator przypisania\n";
    if (this != &other) {
        author = std::move(other.author);
        title = std::move(other.title);
    }
    return *this;
}

