#include <bits/stdc++.h>
using namespace std;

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

    // Store values directly; indices model the complete tree structure.
    array<int,7> vals;
    for (int i = 0; i < 7; ++i) vals[i] = (int)a[i];

    int cnt = (int)a[7];

    // Reverse in-order traversal to get cnt-th largest
    int k = cnt;
    int ans = -1;
    auto left = [](int i){ int li = 2*i+1; return (li < 7) ? li : -1; };
    auto right = [](int i){ int ri = 2*i+2; return (ri < 7) ? ri : -1; };
    int cur = 0;
    vector<int> st; st.reserve(7);
    while (cur != -1 || !st.empty()) {
        while (cur != -1) {
            st.push_back(cur);
            cur = right(cur);
        }
        cur = st.back(); st.pop_back();
        if (--k == 0) { ans = vals[cur]; break; }
        cur = left(cur);
    }

    if (ans != -1) cout << ans << "\n";
    return 0;
}
