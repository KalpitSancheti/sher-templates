#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("O2")

int bsize;
bool comp(const pair<pair<int, int>, int> &a, const pair<pair<int, int>, int> &b) {
    if (a.first.first / bsize != b.first.first / bsize) 
        return (a.first.first / bsize) < (b.first.first / bsize);
    return a.first.second < b.first.second;
}

vector<int> freq(200002, 0);

void solve() {
    int n;
    cin >> n;
    int q;
    cin >> q;
    bsize = ceil(sqrt(n)) + 1;
    
    vector<pair<pair<int, int>, int>> queries;
    vector<int> a(n);
    map<int, int> mp;
    int cnt = 1;
    
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        if (mp[a[i]] == 0) {
            mp[a[i]] = cnt;
            cnt++;
        }
        a[i] = mp[a[i]];
    }
    
    for (int i = 0; i < q; i++) {
        int l, r;
        cin >> l >> r;
        l--; r--;
        queries.push_back({{l, r}, i});
    }
    
    sort(queries.begin(), queries.end(), comp);
    vector<int> ans(q);

    int lastl = 0, lastr = -1, count = 0;
    
    auto add = [&](int x) {
        freq[x]++;
        if (freq[x] == 1) count++;
    };
    
    auto remove = [&](int x) {
        freq[x]--;
        if (freq[x] == 0) count--;
    };

    for (auto &it : queries) {
        int l = it.first.first;
        int r = it.first.second;
        int ind = it.second;

        if (r >= lastr) {
            for (int i = lastr + 1; i <= r; i++) add(a[i]);
        } else {
            for (int i = lastr; i > r; i--) remove(a[i]);
        }

        if (l >= lastl) {
            for (int i = lastl; i < l; i++) remove(a[i]);
        } else {
            for (int i = lastl - 1; i >= l; i--) add(a[i]);
        }

        lastl = l;
        lastr = r;
        ans[ind] = count;
    }

    for (int i = 0; i < q; i++) {
        cout << ans[i] << "\n";
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int tc = 1;
    // cin >> tc;
    while (tc--) {
        solve();
    }
    return 0;
}
