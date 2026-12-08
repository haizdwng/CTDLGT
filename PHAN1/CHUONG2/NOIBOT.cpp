#include <iostream>
using namespace std;

void bubbleSort(int a[], int n) {
  for (int end = n; end > 1; --end) {
    bool changed = false;
    for (int i = 1; i < end; ++i) {
      if (a[i - 1] > a[i]) {
        int temp = a[i - 1];
        a[i - 1] = a[i];
        a[i] = temp;
        changed = true;
      }
    }
    if (!changed) break;
  }
}

int main() {
  int a[] = {7, 2, 9, 4, 1, 5, 3};
  int n = 7;
  bubbleSort(a, n);
  cout << "Ket qua ";
  for (int i = 0; i < n; ++i) cout << a[i] << ' ';
  cout << '\n';
  return 0;
}