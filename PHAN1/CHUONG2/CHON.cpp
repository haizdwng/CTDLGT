#include <iostream>
using namespace std;

void selectionSort(int a[], int n) {
  for (int i = 0; i < n - 1; ++i) {
    int minIndex = i;
    for (int j = i + 1; j < n; ++j) {
      if (a[j] < a[minIndex]) minIndex = j;
    }
    if (minIndex != i) {
      int temp = a[i];
      a[i] = a[minIndex];
      a[minIndex] = temp;
    }
  }
}

int main() {
  int a[] = {7, 2, 9, 4, 1, 5, 3};
  int n = 7;
  selectionSort(a, n);
  cout << "Ket qua: ";
  for (int i = 0; i < n; ++i) cout << a[i] << ' ';
  return 0;
}
