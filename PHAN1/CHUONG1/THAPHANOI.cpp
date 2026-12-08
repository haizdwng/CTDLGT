#include <iostream>
using namespace std;

void thapHaNoi(int n, char nguon, char dich, char trungGian) {
  if (n == 0) return;
  thapHaNoi(n - 1, nguon, trungGian, dich);
  cout << "Chuyen dia " << n << " tu " << nguon << " sang " << dich << '\n';
  thapHaNoi(n - 1, trungGian, dich, nguon);
}

int main() {
  int n = 3;
  thapHaNoi(n, 'A', 'C', 'B');
  return 0;
}
