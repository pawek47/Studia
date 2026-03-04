#pragma once
#include "trojkat.h"
#include <iostream>
using namespace std;
int Trojkat::count = 0;
Trojkat::Trojkat(double a, double b, double c)
	: a(a), b(b), c(c)
{
	cout << "**Konstruktor Trojkata(" << a << "," << b << "," << c << ")" << endl;
	++count;
}
double Trojkat::GetA() const {
	return a;
}
double Trojkat::GetB() const {
	return b;
}
double Trojkat::GetC() const {
	return c;
}
void Trojkat::SetA(double a) {
	this->a = a;
}
void Trojkat::SetB(double b) {
	this->b = b;
}
void Trojkat::SetC(double c) {
	this->c = c;
}
double Trojkat::Obwod() const {
	return a + b + c;
}
double Trojkat::Pole() const {
	double p = Obwod() / 2;
	return  sqrt(p*(p-a)*(p-b)*(p-c));
}
Trojkat::~Trojkat() {
	cout << "**Destruktor Trojkata(" << a << "," << b << "," << c << ")" << endl;
	count--;
}
void Trojkat::Wypisz(std::ostream& out) const {
	cout << "Trojkat: " << endl;
	cout << a << " x " << b << " x " << c;
}
int Trojkat::Zliczanie() const {
	return count;
}
