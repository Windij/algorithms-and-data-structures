#include <iostream>
#include <random>
#include <vector>

const int cMod = 1'000'000'007;

struct HashTable {
  int a;
  int b;
  int m;
  int n;
  std::vector<std::vector<int>> table;

  explicit HashTable(int size) : m(size), n(0), table(size) {
    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist_a(1, cMod - 1);
    std::uniform_int_distribution<int> dist_b(0, cMod - 1);
    a = dist_a(gen);
    b = dist_b(gen);
  }

  int Bucket(int x) const {
    return static_cast<int>(((1LL * a * x + b) % cMod) % m);
  }

  int Find(int x) {
    int chain = Bucket(x);
    for (int i = 0; i < static_cast<int>(table[chain].size()); ++i) {
      if (table[chain][i] == x) {
        return i;
      }
    }
    return -1;
  }

  void Insert(int x) {
    int chain = Bucket(x);
    if (Find(x) == -1) {
      table[chain].push_back(x);
      ++n;
      if (n > m) {
        Rehash();
      }
    }
  }

  void Erase(int x) {
    int chain = Bucket(x);
    int pos = Find(x);
    if (pos != -1) {
      table[chain][pos] = table[chain].back();
      table[chain].pop_back();
      --n;
      if (n > m) {
        Rehash();
      }
    }
  }

  void Rehash() {
    m *= 2;
    std::vector<std::vector<int>> new_hash_table(m);
    for (std::vector<int>& chain : table) {
      for (int x : chain) {
        new_hash_table[Bucket(x)].push_back(x);
      }
    }
    table.swap(new_hash_table);
  }
};

int main() {
  int q;
  std::cin >> q;

  HashTable hash_table(q);

  for (int i = 0; i < q; ++i) {
    char c;
    int x;
    std::cin >> c >> x;

    if (c == '+') {
      hash_table.Insert(x);
    } else if (c == '-') {
      hash_table.Erase(x);
    } else if (c == '?') {
      bool ans = hash_table.Find(x) != -1;
      std::cout << (ans ? "YES" : "NO") << '\n';
    }
  }
}
