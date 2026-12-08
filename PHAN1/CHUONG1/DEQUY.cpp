#include <iostream>
using namespace std;

long long giaiThuaDungDeQuy(int n) {
  if (n <= 1) return 1;
  return n * giaiThuaDungDeQuy(n - 1);
}

long long giaiThuaBangStack(int n) {
  int* st = new int[n > 0 ? n : 1];
  int top = -1;
  while (n > 1) st[++top] = n--;
  long long result = 1;
  while (top >= 0) result *= st[top--];
  delete[] st;
  return result;
}

int main() {
  int n = 5;
  cout << "De quy: " << giaiThuaDungDeQuy(n) << '\n';
  cout << "Dung stack: " << giaiThuaBangStack(n) << '\n';
  return 0;
}
