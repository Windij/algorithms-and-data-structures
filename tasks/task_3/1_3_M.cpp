#include <iostream>
#include <vector>

struct Node {
  int value;
  int id;
  int heap_id = 0;
  Node* parent = nullptr;
  std::vector<Node*> children;
};

bool Compare(Node* root1, Node* root2) {
  if (root1->value == root2->value) {
    return (root1->id > root2->id);
  }
  return (root1->value > root2->value);
}
struct Heap {
  std::vector<Node*> roots;
  Node* minimum = nullptr;

  void SiftUp(Node* v, std::vector<Node*>& nodes) {
    if (v->parent == nullptr) {
      return;
    }
    Node* p = v->parent;
    if (Compare(p, v)) {
      std::swap(v->value, p->value);
      std::swap(v->id, p->id);

      nodes[v->id - 1] = v;
      nodes[p->id - 1] = p;

      SiftUp(p, nodes);
    }
  }
};

Node* Merge(Node* root1, Node* root2) {
  if (Compare(root1, root2)) {
    root1->parent = root2;
    root2->children.push_back(root1);
    return root2;
  }
  root2->parent = root1;
  root1->children.push_back(root2);
  return root1;
}

void AddTree(Heap& heap, Node* now, int a) {
  int i = (int)now->children.size();

  while (true) {
    while (i >= (int)heap.roots.size()) {
      heap.roots.push_back(nullptr);
    }

    if (heap.roots[i] == nullptr) {
      heap.roots[i] = now;
      break;
    }

    now = Merge(now, heap.roots[i]);
    heap.roots[i] = nullptr;
    ++i;
  }
  now->heap_id = a;
  if (heap.minimum == nullptr || Compare(heap.minimum, now)) {
    heap.minimum = now;
  }
}

int Delete(int i, std::vector<Heap>& heaps, std::vector<Node*>& nodes) {
  Node* now = nodes[i - 1];
  Node* now_top = now;
  while (now_top->parent != nullptr) {
    now_top = now_top->parent;
  }
  int a = now_top->heap_id;

  now->value = 0;
  heaps[a].SiftUp(now, nodes);

  int r = (int)now_top->children.size();
  heaps[a].roots[r] = nullptr;
  heaps[a].minimum = nullptr;
  for (Node* elm : heaps[a].roots) {
    if (elm != nullptr &&
        (heaps[a].minimum == nullptr || Compare(heaps[a].minimum, elm))) {
      heaps[a].minimum = elm;
    }
  }
  for (Node* elm : now_top->children) {
    elm->parent = nullptr;
    AddTree(heaps[a], elm, a);
  }
  nodes[i - 1] = nullptr;
  delete now_top;
  return a;
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int q;
  std::cin >> n >> q;

  std::vector<Heap> heaps(n + 1);
  std::vector<Node*> nodes;

  for (int j = 0; j < q; ++j) {
    int c;
    std::cin >> c;

    if (c == 0) {
      int a;
      int x;
      std::cin >> a >> x;
      Node* now = new Node;
      now->value = x;
      now->id = (int)nodes.size() + 1;
      nodes.push_back(now);
      AddTree(heaps[a], now, a);
    } else if (c == 1) {
      int a;
      int b;
      std::cin >> a >> b;
      if (a == b) {
        continue;
      }
      for (Node* elm : heaps[a].roots) {
        if (elm != nullptr) {
          AddTree(heaps[b], elm, b);
        }
      }
      heaps[a].roots.clear();
      heaps[a].minimum = nullptr;

    } else if (c == 2) {
      int i;
      std::cin >> i;
      Delete(i, heaps, nodes);
    } else if (c == 3) {
      int i;
      int x;
      std::cin >> i >> x;

      int a = Delete(i, heaps, nodes);
      Node* now = new Node;
      now->value = x;
      now->id = i;
      nodes[i - 1] = now;
      AddTree(heaps[a], now, a);

    } else if (c == 4) {
      int a;
      std::cin >> a;
      int ans = heaps[a].minimum->value;
      std::cout << ans << '\n';
    } else if (c == 5) {
      int a;
      std::cin >> a;
      int i = heaps[a].minimum->id;
      Delete(i, heaps, nodes);
    }
  }

  for (Node* now : nodes) {
    delete now;
  }

  return 0;
}
