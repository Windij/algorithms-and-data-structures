#include <iostream>
#include <vector>

int main() {
  int num;
  std::cin >> num;
  std::vector<int> a(num);
  for (int i = 0; i < num; ++i) {
    std::cin >> a[i];
  }

  std::vector<int> left(num);
  std::vector<int> right(num);

  for (int i = 0; i < num; ++i) {
    if (i == 0) {
      left[i] = a[i];
      right[i] = a[num - i - 1];
      continue;
    }
    left[i] = std::min(left[i - 1], a[i]);
    right[i] = std::min(right[i - 1], a[num - i - 1]);
  }

  int query;
  std::cin >> query;
  int l;
  int r;
  for (int i = 0; i < query; ++i) {
    std::cin >> l >> r;
    std::cout << std::min(left[l - 1], right[num - r]) << '\n';
  }
  return 0;
}