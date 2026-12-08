#include <iostream>
using namespace std;

const int MAX = 4096;

bool isDigit(char c) {
  return c >= '0' && c <= '9';
}

bool isSpace(char c) {
  return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v';
}

int priority(char c) {
  if (c == '^') return 3;
  if (c == '*' || c == '/') return 2;
  if (c == '+' || c == '-') return 1;
  return 0;
}

void appendOperator(char out[], int& length, char c) {
  out[length++] = c;
  out[length++] = ' ';
}

void toPostfix(const char s[], char out[]) {
  char ops[MAX];
  int top = -1;
  int length = 0;
  bool needOperand = true;
  for (int i = 0; s[i] != '\0';) {
    if (isSpace(s[i])) {
      ++i;
      continue;
    }
    if (isDigit(s[i])) {
      if (!needOperand) throw "Thieu toan tu";
      bool dot = false;
      while (isDigit(s[i]) || s[i] == '.') {
        if (s[i] == '.') {
          if (dot) throw "So khong hop le";
          dot = true;
        }
        out[length++] = s[i++];
      }
      out[length++] = ' ';
      needOperand = false;
      continue;
    }
    char c = s[i++];
    if (c == '(') {
      if (!needOperand) throw "Thieu toan tu";
      ops[++top] = c;
      continue;
    }
    if (c == ')') {
      if (needOperand) throw "Thieu toan hang";
      while (top >= 0 && ops[top] != '(') appendOperator(out, length, ops[top--]);
      if (top < 0) throw "Ngoac sai";
      --top;
      continue;
    }
    if (priority(c) == 0) throw "Ky tu sai";
    if (needOperand) throw "Thieu toan hang";
    while (top >= 0 && ops[top] != '(' &&
            (priority(ops[top]) > priority(c) ||
            (priority(ops[top]) == priority(c) && c != '^'))) {
      appendOperator(out, length, ops[top--]);
    }
    ops[++top] = c;
    needOperand = true;
  }
  if (needOperand) throw "Thieu toan hang";
  while (top >= 0) {
    if (ops[top] == '(') throw "Ngoac sai";
    appendOperator(out, length, ops[top--]);
  }
  out[length] = '\0';
}

int main() {
  char expression[MAX] = {};
  cout << "Nhap bieu thuc trung to: ";
  cin.getline(expression, MAX);
  if (cin.fail() && !cin.eof()) {
    cerr << "Loi: Bieu thuc qua dai\n";
    return 1;
  }
  const char* input = expression[0] == '\0' ? "3 + 4 * 2 / (1 - 5)" : expression;
  try {
    char postfix[MAX * 2] = {};
    toPostfix(input, postfix);
    cout << "Bieu thuc hau to: " << postfix << '\n';
  } catch (const char* message) {
    cerr << "Loi: " << message << '\n';
    return 1;
  }
  return 0;
}
