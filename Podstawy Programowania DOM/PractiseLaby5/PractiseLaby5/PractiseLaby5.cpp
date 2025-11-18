#include<iostream>
using namespace std;
void F(char s[], int a) {
	s[a] = '\0';
}
int main()
{
	char s[15] = "funkcjeWC";
	cout << sizeof s << endl;
	F(s, 3);
	cout << s[0] << endl;
	cout << sizeof s << endl;
	F(s, 5);
	cout << s << endl;
}

