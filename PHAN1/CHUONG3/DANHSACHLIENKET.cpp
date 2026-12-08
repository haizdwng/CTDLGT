#include <iostream>
using namespace std;

class LinkedStack {
  struct Node {
    int value;
    Node* next;
  };

  Node* head = nullptr;

public:
  LinkedStack() = default;
  LinkedStack(const LinkedStack&) = delete;
  LinkedStack& operator=(const LinkedStack&) = delete;

  ~LinkedStack() {
    int ignored;
    while (pop(ignored)) {}
  }

  void push(int x) {
    head = new Node{x, head};
  }

  bool pop(int& out) {
    if (!head) return false;
    Node* old = head;
    out = old->value;
    head = old->next;
    delete old;
    return true;
  }

  bool empty() const {
    return head == nullptr;
  }
};

int main() {
  LinkedStack st;
  st.push(10);
  st.push(20);
  st.push(30);
  int value;
  while (st.pop(value)) cout << "Lay ra: " << value << '\n';
  if (!st.pop(value)) cout << "Ngan xep rong\n";
  return 0;
}
