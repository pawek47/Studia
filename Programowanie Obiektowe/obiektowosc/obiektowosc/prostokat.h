#pragma once
#include "figura.h"
class Prostokat : public FiguraPlaska
{
	public:
		float a;
		float b;
		Prostokat();
		Prostokat(float a, float b);
		double Pole() const override  {
			std::cout << "bezbez";
			return a * b;
		}
		double Obwod() const override{
				return 2 * (a + b);
		}
	protected:
		virtual void Wypisz(std::ostream& out) const override {
			out << "Prostokat o bokach: " << a << " i " << b;
		}


};
