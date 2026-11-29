#include <iostream>
#include <string>
#include <vector>

struct Elem {
  long long value;
  int id;
};

struct Heap {
  std::vector<Elem> heap;
  std::vector<int> queue;

  void Swap(int v, int u) {
    Elem x = heap[v];
    heap[v] = heap[u];
    heap[u] = x;

    queue[heap[v].id] = v;
    queue[heap[u].id] = u;
  }

  void SiftUp(int v) {
    if (v == 0) {
      return;
    }
    int p = (v - 1) / 2;
    if (heap[v].value < heap[p].value) {
      Swap(v, p);
      SiftUp(p);
    }
  }

  void SiftDown(int v) {
    int u = (2 * v) + 1;
    if (u >= static_cast<int>(heap.size())) {
      return;
    }
    if (u + 1 < static_cast<int>(heap.size()) &&
        heap[u + 1].value < heap[u].value) {
      ++u;
    }
    if (heap[u].value < heap[v].value) {
      Swap(v, u);
      SiftDown(u);
    }
  }

  void Insert(long long x, int i) {
    int v = static_cast<int>(heap.size());
    heap.push_back({x, i});
    queue[i] = v;
    SiftUp(v);
  }

  void GetMin() const {
    long long min = heap[0].value;
    std::cout << min << '\n';
  }

  void ExtractMin() {
    Swap(0, static_cast<int>(heap.size()) - 1);
    queue[heap.back().id] = -1;
    heap.pop_back();
    if (!heap.empty()) {
      SiftDown(0);
    }
  }

  void DecreaseKey(int i, long long delta) {
    heap[queue[i]].value -= delta;
    SiftUp(queue[i]);
  }
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Heap heap;
  int q;
  std::cin >> q;
  heap.queue.resize(q + 1, -1);

  std::string str;

  for (int j = 1; j <= q; ++j) {
    std::cin >> str;
    if (str == "insert") {
      long long x;
      std::cin >> x;
      heap.Insert(x, j);
    } else if (str == "getMin") {
      heap.GetMin();
    } else if (str == "extractMin") {
      heap.ExtractMin();
    } else {
      int i;
      long long delta;
      std::cin >> i >> delta;
      heap.DecreaseKey(i, delta);
    }
  }

  return 0;
}
