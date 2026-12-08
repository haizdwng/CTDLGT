#include <iostream>
using namespace std;

long long toHop(int n, int k, long long memo[][67]) {
  if (k == 0 || k == n) return 1;
  if (memo[n][k] != -1) return memo[n][k];
  memo[n][k] = toHop(n - 1, k - 1, memo) + toHop(n - 1, k, memo);
  return memo[n][k];
}

int main() {
  int n = 10, k = 4;
  if (n < 0 || k < 0 || k > n || n > 66) return 1;
  long long memo[67][67];
  for (int i = 0; i <= n; ++i) {
    for (int j = 0; j <= n; ++j) memo[i][j] = -1;
  }
  cout << "Gia tri to hop: " << toHop(n, k, memo) << '\n';
  return 0;
}
