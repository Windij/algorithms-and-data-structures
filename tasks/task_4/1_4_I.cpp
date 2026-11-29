#include <iostream>
#include <vector>

struct Node {
  int l;
  int r;
  int sum = 0;
  Node* left = nullptr;
  Node* right = nullptr;
};

Node* Build(int l, int r, std::vector<Node*>& b) {
  Node* list = new Node();
  b.push_back(list);
  list->l = l;
  list->r = r;
  if (l == r) {
    return list;
  }
  int m = (l + r) / 2;
  list->left = Build(l, m, b);
  list->right = Build(m + 1, r, b);
  return list;
}

Node* Create(Node* v, int p, int x, std::vector<Node*>& b) {
  Node* now = new Node(*v);
  b.push_back(now);
  if (now->l == now->r) {
    now->sum += x;
    return now;
  }

  int m = (now->l + now->r) / 2;
  if (p <= m) {
    Node* next = Create(now->left, p, x, b);
    now->left = next;
  } else {
    Node* next = Create(now->right, p, x, b);
    now->right = next;
  }
  now->sum = now->left->sum + now->right->sum;
  return now;
}

int GetSum(Node* v, int l, int r) {
  if (l > r || v->r < l || r < v->l) {
    return 0;
  }
  if (l <= v->l && v->r <= r) {
    return v->sum;
  }
  return GetSum(v->left, l, r) + GetSum(v->right, l, r);
}

void Clear(std::vector<Node*>& b) {
  for (int i = 0; i < (int)b.size(); ++i) {
    delete b[i];
  }
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int q;
  std::cin >> n >> q;

  std::vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) {
    std::cin >> a[i];
  }

  std::vector<Node*> b;
  std::vector<Node*> roots(n + 1, nullptr);
  roots[0] = Build(1, n, b);
  for (int i = 1; i <= n; ++i) {
    roots[i] = Create(roots[i - 1], a[i], 1, b);
  }

  for (int i = 0; i < q; ++i) {
    int l;
    int r;
    int x;
    int y;
    std::cin >> l >> r >> x >> y;

    int ans = GetSum(roots[r], x, y) - GetSum(roots[l - 1], x, y);
    std::cout << ans << '\n';
  }

  Clear(b);
  return 0;
}
