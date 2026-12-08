#include <iostream>
using namespace std;

void insertionSort(int a[], int n) {
  for (int i = 1; i < n; ++i) {
    int key = a[i];
    int j = i - 1;
    do {
      a[j + 1] = a[j]
      --j;
    } while (j >= 0 && a[j] > key);

    // while (j >= 0 && a[j] > key) {
    //   a[j + 1] = a[j];
    //   --j;
    // }
    a[j + 1] = key;
  }
}

int main() {
  int a[] = {7, 2, 9, 4, 1, 5, 3};
  int n = 7;
  insertionSort(a, n);
  cout << "Ket qua: ";
  for (int i = 0; i < n; ++i) cout << a[i] << ' ';
  return 0;
}