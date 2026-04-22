#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node *left;
    Node *right;
    explicit Node(int v): val(v), left(nullptr), right(nullptr) {}
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<long long> a;
    a.reserve(8);
    long long x;
    for (int i = 0; i < 8; ++i) {
        if (!(cin >> x)) return 0;
        a.push_back(x);
    }

    // Build fixed 7-node tree by level-order indices.
    vector<Node*> nodes(7, nullptr);
    for (int i = 0; i < 7; ++i) nodes[i] = new Node((int)a[i]);
    for (int i = 0; i < 7; ++i) {
        int li = 2 * i + 1, ri = 2 * i + 2;
        if (li < 7) nodes[i]->left = nodes[li];
        if (ri < 7) nodes[i]->right = nodes[ri];
    }

    int cnt = (int)a[7];

    // Reverse in-order traversal to get cnt-th largest
    int k = cnt;
    int ans = -1;
    Node* root = nodes[0];
    stack<Node*> st;
    Node* cur = root;
    while (cur || !st.empty()) {
        while (cur) {
            st.push(cur);
            cur = cur->right;
        }
        cur = st.top(); st.pop();
        if (--k == 0) { ans = cur->val; break; }
        cur = cur->left;
    }

    if (ans != -1) cout << ans << "\n";
    return 0;
}
