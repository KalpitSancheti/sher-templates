#include <bits/stdc++.h>
using namespace std;

const int MOD =1e9+7;

struct Mint {
	int value;
	static const int MOD_value = MOD;
 
	Mint(long long v = 0) {
		value = v % MOD;
		if (value < 0)
			value += MOD;
	}
 
	Mint(long long a, long long b) : value(0) {
		*this += a;
		*this /= b;
	}
 
	Mint &operator+=(Mint const &b) {
		value += b.value;
		if (value >= MOD)
			value -= MOD;
		return *this;
	}
 
	Mint &operator-=(Mint const &b) {
		value -= b.value;
		if (value < 0)
			value += MOD;
		return *this;
	}
 
	Mint &operator*=(Mint const &b) {
		value = (long long) value * b.value % MOD;
		return *this;
	}
 
	friend Mint mexp(Mint a, long long e) {
		Mint res = 1;
		while (e) {
			if (e & 1)
				res *= a;
			a *= a;
			e >>= 1;
		}
		return res;
	}
 
	friend Mint inverse(Mint a) { return mexp(a, MOD - 2); }
 
	Mint &operator/=(Mint const &b) { return *this *= inverse(b); }
	friend Mint operator+(Mint a, Mint const b) { return a += b; }
	friend Mint operator-(Mint a, Mint const b) { return a -= b; }
	friend Mint operator-(Mint const a) { return 0 - a; }
	friend Mint operator*(Mint a, Mint const b) { return a *= b; }
	friend Mint operator/(Mint a, Mint const b) { return a /= b; }
	friend std::ostream &operator<<(std::ostream &os, Mint const &a) { return os << a.value; }
	friend bool operator==(Mint const &a, Mint const &b) { return a.value == b.value; }
	friend bool operator!=(Mint const &a, Mint const &b) { return a.value != b.value; }
};

void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    mint sumF = 0;
    for (int i = 0; i < m; i++) {
        int a, b, f;
        cin >> a >> b >> f;
        sumF += f;
    }
    mi q = 1LL * n * (n - 1) / 2;
    mi ans = 0;
    mi pairs = m;
    for (int i = 0; i < k; i++) {
        ans += sumF / q;
        sumF += pairs / q;
    }
    cout << int(ans) << endl;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int tc = 1;
    cin >> tc;
    while (tc--) {
        solve();
    }
    return 0;
}