#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
#define AMOUNT 20
void GetTwoLowest(vector<int> a) {
	sort(a.begin(), a.end());
	for (int i = 0; i < a.size(); i++) {
		for (int j = 0; j < i; j++) {
			if (i != j && a[i] == a[j]) {
				a[j] = INT_MAX;
			}
		}
	}
	sort(a.begin(), a.end());
	cout << a[0] << " " << a[1] << " ";
}
int main() {
	int n;
	vector <int> numbers;
	int tab[20];
	int k;
	char letter;
	int countA = 0;
	int sum = 0;
	for (int i = 0; i < AMOUNT; i++) {
		tab[i] = 0;
	}
	while (true) {
		cin >> letter;
		if (letter == 'Q')break;
		else {
			switch (letter) {
			case 'A':
				cin >> n;
				if (countA > AMOUNT-1) {
					numbers[countA % AMOUNT] = tab[countA % AMOUNT] = n;
				}
				else {
					tab[countA] = n;
					numbers.push_back(n);
				}
				countA++;
				continue;
			case 'P':
				cin >> k;
				if (k == 1) {
					for (int i = 0; i < numbers.size(); i++) {
						cout << numbers[i] << " ";
					}
				}
				else {
					for (int i = 0; i < numbers.size(); i++) {
						sum = 0;
						for (int j = i; j < k + i && j < numbers.size(); j++) {
							sum += tab[j];
						}
						cout << sum << " ";
					}
				}
				break;

			case 'M':
				GetTwoLowest(numbers);
				break;
			}

		}
		cout << endl;
	}
}