#include <iostream>
#include <random>
#include <vector>

const int cMod = 1'000'000'007;

struct Elem {
  int x;
  int cnt;
};

struct HashTable {
  int a;
  int b;
  int m;
  std::vector<std::vector<Elem>> table;

  explicit HashTable(int size) : m(size), table(size) {
    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist_a(1, cMod - 1);
    std::uniform_int_distribution<int> dist_b(0, cMod - 1);
    a = dist_a(gen);
    b = dist_b(gen);
  }

  int Bucket(int x) const {
    return static_cast<int>(((1LL * a * x + b) % cMod) % m);
  }

  int Find(int x, int chain) const {
    for (int i = 0; i < static_cast<int>(table[chain].size()); ++i) {
      if (table[chain][i].x == x) {
        return i;
      }
    }
    return -1;
  }

  void Insert(int x) {
    int chain = Bucket(x);
    int pos = Find(x, chain);
    if (pos == -1) {
      table[chain].push_back({x, 1});
    } else {
      ++table[chain][pos].cnt;
    }
  }

  bool Erase(int x) {
    int chain = Bucket(x);
    int pos = Find(x, chain);
    if (pos == -1 || table[chain][pos].cnt == 0) {
      return false;
    }
    --table[chain][pos].cnt;
    return true;
  }
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;
  HashTable a_table(n);
  for (int i = 0; i < n; ++i) {
    int a;
    std::cin >> a;
    a_table.Insert(a);
  }

  int m;
  std::cin >> m;
  std::vector<int> ans;

  for (int i = 0; i < m; ++i) {
    int b;
    std::cin >> b;
    if (a_table.Erase(b)) {
      ans.push_back(b);
    }
  }

  std::cout << ans.size() << '\n';
  for (int i = 0; i < static_cast<int>(ans.size()); ++i) {
    if (i > 0) {
      std::cout << ' ';
    }
    std::cout << ans[i];
  }
  std::cout << '\n';
}
