#include <iostream>
using namespace std;

class ArrayStack {
  static const int CAPACITY = 100;
  int data[CAPACITY];
  int topIndex = -1;

public:
  bool push(int x) {
    if (topIndex + 1 == CAPACITY) return false;
    data[++topIndex] = x;
    return true;
  }

  bool pop(int& out) {
    if (topIndex < 0) return false;
    out = data[topIndex--];
    return true;
  }

  bool top(int& out) const {
    if (topIndex < 0) return false;
    out = data[topIndex];
    return true;
  }

  bool empty() const {
    return topIndex < 0;
  }

  int size() const {
    return topIndex + 1;
  }
};

int main() {
  ArrayStack st;
  st.push(10);
  st.push(20);
  st.push(30);
  int value;
  if (st.top(value)) cout << "Dinh ngan xep: " << value << '\n';
  while (st.pop(value)) cout << "Lay ra: " << value << '\n';
  if (!st.pop(value)) cout << "Ngan xep rong\n";
  return 0;
}
