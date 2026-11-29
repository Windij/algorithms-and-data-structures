#include <iostream>
#include <vector>

struct Block {
  long long l;
  long long size;
  int prev = -1;
  int next = -1;
  bool is_free = true;
};

struct Elem {
  long long l;
  long long size;
  int id;
};

struct Heap {
  std::vector<Elem> heap;
  std::vector<int> queue;

  bool Check(int v, int u) const {
    if (heap[v].size != heap[u].size) {
      return heap[v].size > heap[u].size;
    }
    return heap[v].l < heap[u].l;
  }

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

  void Insert(long long l, long long size, int i) {
    if (i >= (int)queue.size()) {
      queue.resize(i + 1, -1);
    }
    int v = (int)heap.size();
    heap.push_back({l, size, i});
    queue[i] = v;
    SiftUp(v);
  }

  Elem Top() const { return heap[0]; }

  void Erase(int i) {
    int v = queue[i];
    Swap(v, (int)heap.size() - 1);
    queue[i] = -1;
    heap.pop_back();
    if (v < (int)heap.size()) {
      if (v > 0 && Check(v, (v - 1) / 2)) {
        SiftUp(v);
      } else {
        SiftDown(v);
      }
    }
  }

  void Pop() { Erase(heap[0].id); }

  bool Empty() const { return heap.empty(); }
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  long long n;
  int q;
  std::cin >> n >> q;

  std::vector<Block> blocks;
  std::vector<int> requests(q + 1, -1);
  Heap heap;

  Block first{1, n};
  blocks.push_back(first);
  heap.Insert(1, n, 0);

  for (int i = 1; i <= q; ++i) {
    long long x;
    std::cin >> x;

    if (x > 0) {
      long long ans = -1;
      if (!heap.Empty() && heap.Top().size >= x) {
        Elem top = heap.Top();
        heap.Pop();
        ans = top.l;

        if (top.size == x) {
          blocks[top.id].is_free = false;
          requests[i] = top.id;
        } else {
          int id = (int)blocks.size();
          Block now{top.l, x};
          now.is_free = false;
          now.prev = blocks[top.id].prev;
          now.next = top.id;
          if (now.prev != -1) {
            blocks[now.prev].next = id;
          }
          blocks[top.id].prev = id;
          blocks[top.id].l += x;
          blocks[top.id].size -= x;

          blocks.push_back(now);
          heap.Insert(blocks[top.id].l, blocks[top.id].size, top.id);
          requests[i] = id;
        }
      }
      std::cout << ans << '\n';
    } else {
      int id = requests[-x];
      if (id == -1) {
        continue;
      }

      requests[-x] = -1;
      blocks[id].is_free = true;
      int r = blocks[id].next;
      if (r != -1 && blocks[r].is_free) {
        heap.Erase(r);
        blocks[id].size += blocks[r].size;
        blocks[id].next = blocks[r].next;
        if (blocks[id].next != -1) {
          blocks[blocks[id].next].prev = id;
        }
      }
      int l = blocks[id].prev;
      if (l != -1 && blocks[l].is_free) {
        heap.Erase(l);
        blocks[id].size += blocks[l].size;
        blocks[id].l = blocks[l].l;
        blocks[id].prev = blocks[l].prev;
        if (blocks[id].prev != -1) {
          blocks[blocks[id].prev].next = id;
        }
      }
      heap.Insert(blocks[id].l, blocks[id].size, id);
    }
  }

  return 0;
}
