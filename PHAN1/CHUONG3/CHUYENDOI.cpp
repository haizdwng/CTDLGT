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

double readNumber(const char s[], int start, int end) {
  int i = start;
  bool negative = false;
  if (i < end && (s[i] == '+' || s[i] == '-')) negative = s[i++] == '-';
  double value = 0;
  bool hasDigit = false;
  while (i < end && isDigit(s[i])) {
    value = value * 10 + s[i++] - '0';
    hasDigit = true;
  }
  if (i < end && s[i] == '.') {
    ++i;
    double factor = 0.1;
    while (i < end && isDigit(s[i])) {
      value += (s[i++] - '0') * factor;
      factor /= 10;
      hasDigit = true;
    }
  }
  if (!hasDigit) throw "So khong hop le";
  if (i < end && (s[i] == 'e' || s[i] == 'E')) {
    ++i;
    bool minus = false;
    if (i < end && (s[i] == '+' || s[i] == '-')) minus = s[i++] == '-';
    if (i == end || !isDigit(s[i])) throw "So khong hop le";
    int exponent = 0;
    while (i < end && isDigit(s[i])) {
      if (exponent < 10000) exponent = exponent * 10 + s[i] - '0';
      ++i;
    }
    for (int j = 0; j < exponent && value != 0; ++j) {
      if (minus) value /= 10;
      else {
        if (value > 1.7976931348623157e307) throw "So vuot gioi han";
        value *= 10;
      }
    }
  }
  if (i != end) throw "So khong hop le";
  if (value > 1.7976931348623157e308) throw "So vuot gioi han";
  return negative ? -value : value;
}

double logarithm(double x) {
  const double LN2 = 0.6931471805599453;
  int scale = 0;
  while (x >= 2) {
    x /= 2;
    ++scale;
  }
  while (x < 1) {
    x *= 2;
    --scale;
  }
  double z = (x - 1) / (x + 1);
  double term = z;
  double sum = 0;
  for (int i = 1; i <= 59; i += 2) {
    sum += term / i;
    term *= z * z;
  }
  return 2 * sum + scale * LN2;
}

double exponential(double x) {
  const double LN2 = 0.6931471805599453;
  if (x > 709.782712893384) throw "Ket qua vuot gioi han";
  if (x < -745.133219101941) return 0;
  int scale = static_cast<int>(x / LN2);
  double r = x - scale * LN2;
  double term = 1;
  double sum = 1;
  for (int i = 1; i <= 30; ++i) {
    term *= r / i;
    sum += term;
  }
  while (scale > 0) {
    sum *= 2;
    --scale;
  }
  while (scale < 0) {
    sum /= 2;
    ++scale;
  }
  if (sum > 1.7976931348623157e308) throw "Ket qua vuot gioi han";
  return sum;
}

double power(double a, double b) {
  if (b == 0) return 1;
  if (a == 0) {
    if (b < 0) throw "Chia cho 0";
    return 0;
  }
  double magnitude = b < 0 ? -b : b;
  if (magnitude < 9007199254740992.0) {
    long long n = static_cast<long long>(magnitude);
    if (magnitude == n) {
      if (b < 0) a = 1 / a;
      double result = 1;
      while (n > 0) {
        if (n % 2 != 0) result *= a;
        n /= 2;
        if (n > 0) a *= a;
      }
      return result;
    }
    if (a < 0) throw "Luy thua khong hop le";
  }
  if (a < 0) a = -a;
  return exponential(b * logarithm(a));
}

double evalPostfix(const char s[]) {
  double st[MAX];
  int top = -1;
  for (int i = 0; s[i] != '\0';) {
    if (isSpace(s[i])) {
      ++i;
      continue;
    }
    int start = i;
    while (s[i] != '\0' && !isSpace(s[i])) ++i;
    char c = s[start];
    bool isOperator = i - start == 1 &&
                      (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
    if (!isOperator) {
      st[++top] = readNumber(s, start, i);
      continue;
    }
    if (top < 1) throw "Thieu toan hang";
    double b = st[top--];
    double a = st[top--];
    double value = 0;
    if (c == '+') value = a + b;
    else if (c == '-') value = a - b;
    else if (c == '*') value = a * b;
    else if (c == '/') {
      if (b == 0) throw "Chia cho 0";
      value = a / b;
    } else value = power(a, b);
    if (!(value <= 1.7976931348623157e308 && value >= -1.7976931348623157e308)) {
      throw "Ket qua vuot gioi han";
    }
    st[++top] = value;
  }
  if (top != 0) throw "Bieu thuc sai";
  return st[top];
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
    cout << "Hau to: " << postfix << '\n';
    double result = evalPostfix(postfix);
    cout << "Ket qua: " << result << '\n';
  } catch (const char* message) {
    cerr << "Loi: " << message << '\n';
    return 1;
  }
  return 0;
}
