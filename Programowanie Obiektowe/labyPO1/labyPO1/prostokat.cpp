#pragma once
#include "prostokat.h"
#include <iostream> 
using namespace std;
int Prostokat::count = 0;
Prostokat::Prostokat(double a, double b)
	: a(a), b(b)
{
	cout << "**Konstruktor Prostokata(" << a << "," << b << ")" << endl;
	count++;
}
double Prostokat::GetA() const {
	return a;
}
double Prostokat::GetB() const {
	return b;
}
void Prostokat::SetA(double a) {
	this->a = a;
}
void Prostokat::SetB(double b) {
	this->b = b;
}
double Prostokat::Obwod() const {
	return 2 * (a + b);
}
double Prostokat::Pole() const {
	return a * b;
}
void Prostokat::Wypisz(std::ostream& out) const {
	cout << "Prostok¹t: " << endl;
	cout << Prostokat::a << " x " << Prostokat::b;
}
Prostokat::~Prostokat() {
	cout << "**Destruktor Prostokata(" << a << "," << b << ")" << endl;
	count--;
}
int Prostokat::Zliczanie() const {
	return count;
}
