#include <iostream>
#include <random>
#include <chrono>

using namespace std;

struct Treap {
    struct Node {
        int id;
        long long price;
        unsigned int priority;
        int size;
        long long sum;
        Node* left;
        Node* right;
    };

    static const int MAXN = 2000000;

    Node pool[MAXN];
    int pool_top;
    Node* free_stack[MAXN];
    int free_top;
    Node* root;
    int cnt;
    mt19937 rng;

    Treap() : pool_top(0), free_top(0), root(nullptr), cnt(0),
              rng(chrono::steady_clock::now().time_since_epoch().count()) {}

    Node* alloc_node(int id, long long price) {
        Node* t = (free_top > 0) ? free_stack[--free_top] : &pool[pool_top++];
        t->id       = id;
        t->price    = price;
        t->priority = rng();
        t->size     = 1;
        t->sum      = price;
        t->left     = nullptr;
        t->right    = nullptr;
        return t;
    }

    void free_node(Node* t) {
        free_stack[free_top++] = t;
    }

    int sz(Node* t)       { return t ? t->size : 0; }
    long long sm(Node* t) { return t ? t->sum  : 0LL; }

    void update(Node* t) {
        if (t) {
            t->size = 1 + sz(t->left) + sz(t->right);
            t->sum  = t->price + sm(t->left) + sm(t->right);
        }
    }

    pair<Node*, Node*> split(Node* t, int key) {
        if (!t) return make_pair((Node*)nullptr, (Node*)nullptr);
        if (t->id <= key) {
            pair<Node*, Node*> p = split(t->right, key);
            t->right = p.first;
            update(t);
            return make_pair(t, p.second);
        } else {
            pair<Node*, Node*> p = split(t->left, key);
            t->left = p.second;
            update(t);
            return make_pair(p.first, t);
        }
    }

    Node* merge(Node* l, Node* r) {
        if (!l) return r;
        if (!r) return l;
        if (l->priority > r->priority) {
            l->right = merge(l->right, r);
            update(l);
            return l;
        } else {
            r->left = merge(l, r->left);
            update(r);
            return r;
        }
    }

    void add(int id, long long price) {
        pair<Node*, Node*> p1 = split(root, id - 1);
        pair<Node*, Node*> p2 = split(p1.second, id);
        Node* l   = p1.first;
        Node* mid = p2.first;
        Node* r2  = p2.second;

        if (mid) {
            mid->price = price;
            update(mid);
        } else {
            mid = alloc_node(id, price);
            cnt++;
        }
        root = merge(merge(l, mid), r2);
    }

    void del(int id) {
        pair<Node*, Node*> p1 = split(root, id - 1);
        pair<Node*, Node*> p2 = split(p1.second, id);
        Node* l   = p1.first;
        Node* mid = p2.first;
        Node* r2  = p2.second;

        if (mid) {
            free_node(mid);
            cnt--;
        }
        root = merge(l, r2);
    }

    long long sum_range(int id_min, int id_max) {
        pair<Node*, Node*> p1 = split(root, id_min - 1);
        pair<Node*, Node*> p2 = split(p1.second, id_max);
        Node* l   = p1.first;
        Node* mid = p2.first;
        Node* r2  = p2.second;

        long long result = sm(mid);
        root = merge(merge(l, mid), r2);
        return result;
    }

    int count() {
        return cnt;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    static Treap treap;

    char op;
    while (cin >> op) {
        if (op == 'A') {
            int id; long long price;
            cin >> id >> price;
            treap.add(id, price);
        } else if (op == 'D') {
            int id;
            cin >> id;
            treap.del(id);
        } else if (op == 'S') {
            int a, b;
            cin >> a >> b;
            cout << treap.sum_range(a, b) << '\n';
        } else if (op == 'C') {
            cout << treap.count() << '\n';
        }
    }
    return 0;
}