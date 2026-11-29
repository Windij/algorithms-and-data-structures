#include <deque>
#include <iostream>

int main() {
  int n;
  std::cin >> n;

  std::deque<int> left;
  std::deque<int> right;

  for (int i = 0; i < n; ++i) {
    char c;
    std::cin >> c;

    if (c == '-') {
      int ans = 0;
      ans = left.front();
      left.pop_front();
      std::cout << ans << '\n';
    } else {
      int x;
      std::cin >> x;

      if (c == '+') {
        right.push_back(x);
      } else {
        left.push_back(x);
      }
    }
    while ((!right.empty()) && (right.size() > left.size())) {
      int x = right.front();
      left.push_back(x);
      right.pop_front();
    }
    while ((!left.empty()) && (left.size() > right.size() + 1)) {
      int x = left.back();
      right.push_front(x);
      left.pop_back();
    }
  }

  return 0;
}
