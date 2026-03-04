#pragma once
#include "figura.h" 
class Prostokat : public FiguraPlaska {
private:
	double a, b;
	static int count;
protected:
	void Wypisz(std::ostream& out) const override;
public:
	Prostokat(double a, double b);
	double GetA() const;
	void SetA(double a);
	double GetB() const;
	void SetB(double b);
	double Obwod() const override;
	double Pole() const override;
	int Zliczanie() const override;
	~Prostokat() override;
};
