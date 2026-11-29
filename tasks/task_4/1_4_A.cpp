#include <iostream>
#include <vector>

struct Pair {
  int s1;
  int i1;
  int s2;
  int i2;
};

Pair Merge(Pair a, Pair b) {
  if (a.i1 == -1) {
    return b;
  }
  if (b.i1 == -1) {
    return a;
  }
  Pair result{0, -1, 0, -1};

  if (a.s1 < b.s1) {
    result.s1 = a.s1;
    result.i1 = a.i1;
    if (a.i2 != -1 && a.s2 <= b.s1) {
      result.s2 = a.s2;
      result.i2 = a.i2;
    } else {
      result.s2 = b.s1;
      result.i2 = b.i1;
    }
  } else if (a.s1 == b.s1) {
    result.s1 = a.s1;
    result.i1 = a.i1;
    if (a.i1 == b.i1) {
      if (a.i2 == -1) {
        result.s2 = b.s2;
        result.i2 = b.i2;
      } else if (b.i2 == -1 || a.s2 <= b.s2) {
        result.s2 = a.s2;
        result.i2 = a.i2;
      } else {
        result.s2 = b.s2;
        result.i2 = b.i2;
      }
    } else {
      result.s2 = b.s1;
      result.i2 = b.i1;
    }
  } else {
    result.s1 = b.s1;
    result.i1 = b.i1;
    if (b.i2 != -1 && b.s2 <= a.s1) {
      result.s2 = b.s2;
      result.i2 = b.i2;
    } else {
      result.s2 = a.s1;
      result.i2 = a.i1;
    }
  }
  return result;
}

int main() {
  int n;
  int q;
  std::cin >> n >> q;

  std::vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  std::vector<int> lg(n + 1);
  for (int i = 2; i <= n; ++i) {
    lg[i] = lg[i / 2] + 1;
  }

  int size = lg[n] + 1;
  std::vector<std::vector<Pair>> st(size, std::vector<Pair>(n));
  for (int k = 0; k < size; ++k) {
    for (int i = 0; i + (1 << k) <= n; ++i) {
      if (k == 0) {
        st[k][i] = {a[i], i, 0, -1};
      } else {
        st[k][i] = Merge(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
      }
    }
  }

  for (int i = 0; i < q; ++i) {
    int l;
    int r;
    std::cin >> l >> r;
    --l;
    --r;

    int s = lg[r - l + 1];
    int ans = Merge(st[s][l], st[s][r - (1 << s) + 1]).s2;
    std::cout << ans << '\n';
  }

  return 0;
}
