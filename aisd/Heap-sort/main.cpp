#include <iostream>
#include <vector>
#include <sstream>
#include <string>

void heapify(std::vector<int>& arr, int n, int i) {
    int largest = i;
    int left    = 2 * i + 1;
    int right   = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;

    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i) {
        std::swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

void heapSort(std::vector<int>& arr) {
    int n = arr.size();

    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i > 0; i--) {
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;

        std::vector<int> numbers;
        std::istringstream iss(line);
        int x;
        while (iss >> x)
            numbers.push_back(x);

        if (numbers.empty()) continue;

        heapSort(numbers);

        for (int i = 0; i < (int)numbers.size(); i++) {
            if (i > 0) std::cout << ' ';
            std::cout << numbers[i];
        }
        std::cout << '\n';
    }

    return 0;
}