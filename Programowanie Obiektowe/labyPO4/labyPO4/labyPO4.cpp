#include <iostream>
#include <initializer_list>
#include <utility> 
#include <algorithm>

class Vector {
    double* array;
    std::size_t size;

public:
    Vector(std::initializer_list<double> initList)
        : size(initList.size()), array{ new double[initList.size()] }
    {
        std::size_t i = 0;
        for (double v : initList) {
            array[i] = v;
            i++;
        }
    }
    Vector(std::size_t size) : size(size), array(new double[size]) {
        std::cout << "Vector(" << size << ")" << std::endl;
    }
    Vector(const Vector& other)
        : size{ other.size }, array{ new double[other.size] }
    {
        std::cout << "Vector(const Vector&)" << std::endl;
        for (std::size_t i = 0; i < size; i++) {
            array[i] = other.array[i];
        }
    }
    Vector(Vector&& other) {
        std::cout << "Vector(Vector&&)" << std::endl;
        array = other.array; //Pobranie wskaźnika na dane
        size = other.size; //Kopiowanie rozmiaru wektora
        other.array = nullptr; //Usuwanie odniesienia do danych obiekcie other
        other.size = 0; //Ustawianie rozmiaru wektora na 0
    }

    Vector& operator=(Vector&& right) {
        std::cout << "operator=(Vector&&)" << std::endl;
        std::swap(array, right.array); //Zamiana wskaźników na tablice miejscami
        std::swap(size, right.size); //Zamiana informacji o wielkości tablicy
        return *this;
    }
    //Po wyjściu z ciała operatora obiekt na który wskazuje 

    std::size_t GetSize() const {
        return size;
    }
   

    const double& operator[](std::size_t i) const {
        return array[i];
    }

    double& operator[](std::size_t i) {
        return array[i];
    }

    ~Vector() {
        if (array != nullptr) {
            std::cout << "Releasing memory " << array << std::endl;
            delete[] array;
        }
    }
};
Vector generuj(double poczatek, double koniec, double krok) {
    std::size_t liczba = floor((koniec - poczatek) / krok);
    Vector result(liczba);

    for (std::size_t i = 0; i < liczba; i++)
    {
        result[i] = poczatek + i * krok;
    }
    return result;
}
std::ostream& operator<<(std::ostream& ostr, const Vector& v) {
    ostr << "Vector{";
    for (std::size_t i = 0; i < v.GetSize(); i++) {
        if (i > 0)
            ostr << ',';
        ostr << v[i];
    }
    ostr << '}';
    return ostr;
}
Vector podzielPrzez2(const Vector& arg) {
    std::cout << "podzielPrzez2(const Vector&)" << std::endl;
    Vector result = arg;

    for (std::size_t i = 0; i < result.GetSize(); i++)
    {
        result[i] = result[i] / 2;
    }
    return result;
}
Vector podzielPrzez2(Vector&& arg) {
    std::cout << "podzielPrzez2(Vector&&)" << std::endl;
    /*
    * Mimo iż arg jest R-referencją, należy zastosować std::move,
    * aby wykorzystać jej właściwości. Bez tego zostanie wywołany
    * konstruktor kopiujący. Jest to cecha języka wymuszająca na
    * programiście jawne określenie miejsca w którym zostają użyte
    * specjalne właściwości R-referencji.
    */
    Vector result = std::move(arg);

    for (std::size_t i = 0; i < result.GetSize(); i++)
    {
        result[i] = result[i] / 2;
    }
    return result;
}
int main() {
    Vector v1 = { 1,2,3 };
    Vector v2 = podzielPrzez2(v1);
    Vector v3 = podzielPrzez2(Vector{ 6,5,4 });
    Vector v4 = { 10,9,8 };
    Vector v5 = podzielPrzez2(std::move(v4));
    std::cout << "v1: " << v1 << std::endl;
    std::cout << "v2: " << v2 << std::endl;
    std::cout << "v3: " << v3 << std::endl;
    std::cout << "v4: " << v4 << std::endl;
    std::cout << "v5: " << v5 << std::endl;
}






