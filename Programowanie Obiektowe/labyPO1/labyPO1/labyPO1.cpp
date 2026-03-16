#include "figura.h"
#include "trojkat.h"
#include "prostokat.h"
#include <iostream>
using namespace std;
int main()
{
	Trojkat t1(3, 4, 5);
	Trojkat t2(3, 4, 5);
	Prostokat p1(3, 4);
	Prostokat p2(2, 4);
	Prostokat p3(1, 4);
	std::cout << t1.Zliczanie() << endl;
	std::cout << p1.Zliczanie() << endl;	
}