#include <iostream>
using namespace std;

void quickImpl(int a[], int left, int right) {
  if (left >= right) return;
  int pivot = a[left + (right - left) / 2];
  int i = left, j = right;
  while (i <= j) {
    while (a[i] < pivot) ++i;
    while (a[j] > pivot) --j;
    if (i <= j) {
      int temp = a[i];
      a[i] = a[j];
      a[j] = temp;
      ++i;
      --j;
    }
  }
  if (left < j) quickImpl(a, left, j);
  if (i < right) quickImpl(a, i, right);
}

void quickSort(int a[], int n) {
  if (n > 1) quickImpl(a, 0, n - 1);
}


int main() {
  int a[] = {7, 2, 9, 4, 1, 5, 3};
  int n = 7;
  quickSort(a, n);
  cout << "Ket qua ";
  for (int i = 0; i < n; ++i) cout << a[i] << ' ';
  cout << '\n';
  return 0;
}
