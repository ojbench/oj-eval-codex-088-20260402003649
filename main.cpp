#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node(int v): val(v), next(nullptr) {}
};

struct QueueList {
    Node* head;
    Node* tail;
    size_t sz;
    QueueList(): head(nullptr), tail(nullptr), sz(0) {}
    ~QueueList() { clear(); }

    void push_back(int v) {
        Node* n = new Node(v);
        if (!head) {
            head = tail = n;
        } else {
            tail->next = n;
            tail = n;
        }
        ++sz;
    }

    bool empty() const { return sz == 0; }
    size_t size() const { return sz; }

    int front() const { return head ? head->val : -1; }

    int pop_front() {
        if (!head) return -1;
        Node* n = head;
        int v = n->val;
        head = head->next;
        if (!head) tail = nullptr;
        delete n;
        --sz;
        return v;
    }

    void move_front_to_back() {
        if (sz <= 1) return;
        Node* n = head;
        head = head->next;
        n->next = nullptr;
        tail->next = n;
        tail = n;
    }

    void clear() {
        while (head) {
            Node* n = head;
            head = head->next;
            delete n;
        }
        tail = nullptr;
        sz = 0;
    }
};

// Compute last remaining card for Josephus-like process:
// Move front to back, then discard front repeatedly until one remains.
// Equivalent to: result = 2*(n - 2^floor(log2 n)) or n if n is power of two.
static long long last_card(long long n){
    if (n <= 0) return 0;
    // find highest power of 2 <= n
    unsigned long long un = static_cast<unsigned long long>(n);
    unsigned long long p = 1ULL << (63 - __builtin_clzll(un));
    unsigned long long L = un - p;
    return static_cast<long long>(2ULL * L + 1ULL);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long id, n;
    if (!(cin >> id >> n)) return 0;

    if (id == 1) {
        // simulate with custom linked list and output top after each round (n-1 lines)
        QueueList q;
        for (int i = 1; i <= n; ++i) q.push_back(i);
        for (long long round = 1; round <= n - 1; ++round) {
            // step 1: move front to back
            q.move_front_to_back();
            // step 2: discard new front
            q.pop_front();
            if (!q.empty()) cout << q.front() << '\n';
        }
        // cleanup by destructor
    } else if (id == 2) {
        cout << last_card(n) << '\n';
    } else {
        // undefined id; do nothing or output nothing
    }
    return 0;
}
