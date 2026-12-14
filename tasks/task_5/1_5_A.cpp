#include <iostream>

const int cMod = 1000000000;

struct Node {
  int key = 0;
  int height = 1;
  Node* left = nullptr;
  Node* right = nullptr;
};

int Height(const Node* v) {
  if (v == nullptr) {
    return 0;
  }
  return v->height;
}

void FixHeight(Node* v) {
  if (v == nullptr) {
    return;
  }
  int l = Height(v->left);
  int r = Height(v->right);
  v->height = (l < r ? r : l) + 1;
}

int Balance(const Node* v) {
  if (v == nullptr) {
    return 0;
  }
  int l = Height(v->left);
  int r = Height(v->right);

  return l - r;
}

Node* RotateLeft(Node* v) {
  Node* u = v->right;

  if (u == nullptr) {
    return v;
  }

  v->right = u->left;
  u->left = v;

  FixHeight(v);
  FixHeight(u);
  return u;
}

Node* RotateRight(Node* v) {
  Node* u = v->left;

  if (u == nullptr) {
    return v;
  }

  v->left = u->right;
  u->right = v;

  FixHeight(v);
  FixHeight(u);
  return u;
}

Node* Rebalance(Node* v) {
  FixHeight(v);
  int delta = Balance(v);

  if (delta == -2) {
    if (Balance(v->right) > 0) {
      v->right = RotateRight(v->right);
    }
    return RotateLeft(v);
  }
  if (delta == 2) {
    if (Balance(v->left) < 0) {
      v->left = RotateLeft(v->left);
    }
    return RotateRight(v);
  }

  return v;
}

void Clear(Node* v) {
  if (v == nullptr) {
    return;
  }
  Clear(v->left);
  Clear(v->right);
  delete v;
}

Node* Insert(Node* v, int x) {
  if (v == nullptr) {
    Node* u = new Node;
    u->key = x;
    return u;
  }

  if (v->key == x) {
    return v;
  }
  if (x < v->key) {
    v->left = Insert(v->left, x);
  } else {
    v->right = Insert(v->right, x);
  }
  return Rebalance(v);
}

int LowerBound(const Node* v, int x) {
  if (v == nullptr) {
    return -1;
  }

  if (x > v->key) {
    return LowerBound(v->right, x);
  }
  if (x == v->key) {
    return x;
  }
  int ans = LowerBound(v->left, x);
  if (ans == -1) {
    return v->key;
  }
  return ans;
}

int main() {
  int q;
  std::cin >> q;

  Node* root = nullptr;
  int last_y = 0;
  char last_c = '+';

  for (int i = 0; i < q; ++i) {
    char c;
    int x;
    std::cin >> c >> x;

    if (c == '+') {
      if (last_c == '?') {
        x = (x + last_y) % cMod;
      }

      root = Insert(root, x);
      last_c = '+';
    } else {
      last_c = '?';

      int ans = LowerBound(root, x);
      last_y = ans;
      std::cout << ans << '\n';
    }
  }
  Clear(root);
}
