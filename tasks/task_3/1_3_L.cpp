#include <iostream>
#include <vector>

const int cClear = 6;

struct Elem {
  int value;
  int id;
};

struct Heap {
  std::vector<Elem> heap;
  bool is_min = true;

  bool Check(int v, int u) {
    if (is_min) {
      return heap[v].value < heap[u].value;
    }
    return heap[v].value > heap[u].value;
  }

  void Swap(int v, int u) {
    Elem x = heap[v];
    heap[v] = heap[u];
    heap[u] = x;
  }

  void SiftUp(int v) {
    if (v == 0) {
      return;
    }
    int p = (v - 1) / 2;
    if (Check(v, p)) {
      Swap(v, p);
      SiftUp(p);
    }
  }

  void SiftDown(int v) {
    int u = (2 * v) + 1;
    if (u >= (int)heap.size()) {
      return;
    }
    if (u + 1 < (int)heap.size() && Check(u + 1, u)) {
      ++u;
    }
    if (Check(u, v)) {
      Swap(v, u);
      SiftDown(u);
    }
  }

  void Insert(int x, int i) {
    heap.push_back({x, i});
    SiftUp((int)heap.size() - 1);
  }

  Elem Top() const { return heap[0]; }

  void Pop() {
    Swap(0, (int)heap.size() - 1);
    heap.pop_back();
    if (!heap.empty()) {
      SiftDown(0);
    }
  }

  bool Empty() const { return heap.empty(); }

  void Clear() { heap.clear(); }
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;

  Heap a;
  Heap b;
  b.is_min = false;
  std::vector<bool> deleted(q, false);
  int size = 0;

  for (int i = 0; i < q; ++i) {
    int c;
    std::cin >> c;

    if (c == 0) {
      int x;
      std::cin >> x;

      a.Insert(x, i);
      b.Insert(x, i);
      ++size;
      std::cout << "ok\n";
    } else if (c == 1 || c == 2) {
      if (size == 0) {
        std::cout << "error\n";
        continue;
      }

      while (!a.Empty() && deleted[a.Top().id]) {
        a.Pop();
      }

      int ans = 0;
      ans = a.Top().value;
      if (c == 1) {
        deleted[a.Top().id] = true;
        a.Pop();
        --size;
      }
      std::cout << ans << '\n';
    } else if (c == 3 || c == 4) {
      if (size == 0) {
        std::cout << "error\n";
        continue;
      }
      while (!b.Empty() && deleted[b.Top().id]) {
        b.Pop();
      }
      int ans = 0;
      ans = b.Top().value;
      if (c == 3) {
        deleted[b.Top().id] = true;
        b.Pop();
        --size;
      }
      std::cout << ans << '\n';
    } else if (c == 5) {
      std::cout << size << '\n';
    } else if (c == cClear) {
      a.Clear();
      b.Clear();
      size = 0;
      std::cout << "ok\n";
    }
  }

  return 0;
}
