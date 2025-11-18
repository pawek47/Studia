#include <iostream>
#include<stdlib.h>
#include<time.h>
#include <vector>
#include <algorithm>
using namespace std;
void Zadanie2() {
#define SIZE 3

    int arr1[SIZE], arr2[SIZE], join[2 * SIZE], i;
    for (i = 0; i < SIZE; i++) cin >> arr1[i];
    for (i = 0; i < SIZE; i++) cin >> arr2[i];

    for (int k = 0; k < 2 * SIZE; k++) {
        if(k%2==0){
            join[k] = arr1[k/2];
        }
        else {
            join[k] = arr2[k/2];
        }
    }
	for (int i = 0; i < 2 * SIZE; i++) {
        if (i % 2 == 0) 
            cout << join[i] << " "; 
        else
			cout << join[2 * SIZE - i] << " ";
    }
    
}
int losuj_ocene() { 
    int r = rand() % 105;
    if (r < 20) return 0; //2.0
    else if (r < 35) return 1; //3.0
    else if (r < 60) return 2; //3.5
    else if(r<80) return 3; //4.0
    else if(r<90) return 4; //4.5
    else if(r<100) return 5; //5.0
	else return 6; //5.5
}
void Zadanie3() {
#define SIZE 250

        const double ratings[] = { 2, 3, 3.5, 4, 4.5, 5, 5.5 };
        int results[SIZE], stat[7] = {}, i;
        int sum = 0;
        double avg = 0;
        int number_of_ratings_over_avg = 0;
        srand(time(NULL)); 
        for (i = 0; i < SIZE; i++)
            results[i] = losuj_ocene(); // losowanie indeksu oceny
        for (i = 0; i < SIZE; i++) 
			stat[results[i]]++; // zliczanie wystąpień ocen
        for (i = 0; i < 7; i++)
            cout << ratings[i] << " _-_ " << stat[i] << endl;
        for (i = 0; i < 7; i++) {
            sum = sum + (stat[i] * ratings[i]);
        }
        avg = (double)sum / SIZE;
        for (i = 0; i < 7; i++) {
            if ( ratings[i] > avg) {
                number_of_ratings_over_avg += stat[i];
            }
            else;
        }
        for (int i = 0; i < SIZE; i++) {
        }
        cout << "ocen powyzej 2.0 jest: " << SIZE - stat[0] << endl;
        cout << "Srednia ocen to: " << avg << endl;
        cout << "Ocen powyzej sredniej jest: " << number_of_ratings_over_avg << endl;
        
}
void Zadanie5() {
#define SIZE 5
    int numbers[SIZE];
    for (int i = 0; i < SIZE; i++) {
        cin >> numbers[i];
    }
    for (int j = 1; j < SIZE; j++) {
        for (int i = 0; i < SIZE; i++) {
            if (numbers[j] == numbers[i] && i!=j) {
                numbers[i] = -1;
            }
        }
    }
    for (int i = 0; i < SIZE; i++) {
        if (numbers[i] != -1) {
            cout << numbers[i];
        }
    }
}
void Zadanie6() {
#define SIZE 5
    int numbers[SIZE];
    for (int i = 0; i < SIZE; i++) {
        cin >> numbers[i];
    }
    for (int j = 1; j < SIZE; j++) {
        for (int i = 0; i < SIZE; i++) {
            if (numbers[j] > numbers[i]) {
            }
            else if (numbers[j] == numbers[i]) {
            }
        }
    }

}
void Zadanie7() {
    int numbers;
    vector <int> all_numbers;
    double mediana;
    int how_many_numbers = 0;
  //  while (cin >> numbers) {
  //      all_numbers.push_back(numbers);
  //   }
    while (true) {
        int x;
        if (!(cin >> x)) break;           // non-number or EOF
        all_numbers.push_back(x);
        if (cin.peek() == '\n') break;    // stop at end of the current line
    }
    how_many_numbers = all_numbers.size();
    sort(all_numbers.begin(), all_numbers.end());

    if (all_numbers.size() % 2 == 0) {
        mediana = (double)((all_numbers[how_many_numbers / 2] + all_numbers[how_many_numbers + 1]) / 2);
    }
    else
        mediana = all_numbers[how_many_numbers / 2];
    cout << mediana;
}
int main()
{
	//Zadanie2();
    //Zadanie3();
    //Zadanie5();
    //Zadanie6();
    Zadanie7();
}

