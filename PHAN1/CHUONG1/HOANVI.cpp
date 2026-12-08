#include <iostream>
using namespace std;

void in(int pos, int a[], int n) {
  if (pos == n) {
    return;
  }

  cout << a[pos] << ' ';
  in(pos + 1, a, n);
}

void sinh(int pos, int value, int a[], bool used[], int n) {
  if (pos == n) {
    in(0, a, n);
    cout << '\n';
    return;
  }

  if (value > n) return;

  if (!used[value]) {
    used[value] = true;
    a[pos] = value;

    sinh(pos + 1, 1, a, used, n);

    used[value] = false;
  }

  sinh(pos, value + 1, a, used, n);
}

int main() {
  int n = 3;
  int* a = new int[n];
  bool* used = new bool[n + 1]();

  sinh(0, 1, a, used, n);

  delete[] a;
  delete[] used;

  return 0;
}