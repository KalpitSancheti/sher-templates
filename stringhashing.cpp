//string hashing
#include <bits/stdc++.h>
using namespace std;
#define int long long int
int expo(int a, int b, int mod) {int res = 1; while (b > 0) {if (b & 1)res = (res * a) % mod; a = (a * a) % mod; b = b >> 1;} return res;}
 
int mminvprime(int a, int b) {return expo(a, b - 2, b);}
struct Hashing {
    string s;
    int p = 30;
    int m = 1e9 + 7;
    int n;
    vector<int> prefixHash;
    vector<int> powersOfP;
    vector<int> inversePowersOfP;
    Hashing(string queryString) {
        s = queryString;
        n = s.size();
        prefixHash.resize(n);
        powersOfP.resize(n);
        inversePowersOfP.resize(n);
        calculatePowersAndInversePowersOfP();
        calculatePrefixHashes();
    }
    void calculatePowersAndInversePowersOfP() { // O(n)
        int currentPower = 1;
        for (int i = 0; i < n; i++) {
            powersOfP[i] = currentPower;
            currentPower = (currentPower * p) % m;
        }
        inversePowersOfP[n - 1] = mminvprime(powersOfP[n - 1], m);
        for (int i = n - 2; i >= 0; i--) {
            inversePowersOfP[i] = (inversePowersOfP[i + 1] * p) % m;
        }
    }
    void calculatePrefixHashes() {
        int hashSoFar = 0;
        for (int i = 0; i < n; i++) {
            hashSoFar = (hashSoFar + (s[i] - 'a' + 1) * powersOfP[i]) % m;
            prefixHash[i] = hashSoFar;
        }
    }
 
    int substringHash(int l, int r) {  // O(1)
        int val1 = prefixHash[r];
        int val2 = l > 0 ? prefixHash[l - 1] : 0LL;
        return ((val1 - val2 + m) * inversePowersOfP[l]) % m;
    }
};
void solve() {
    string a,b;
    cin>>a>>b;
    int n=a.length();
    int m=b.length();
    Hashing H1=Hashing(a);
    Hashing H2=Hashing(b);
    int pattern=H2.substringHash(0,m-1);
    int ans=0;
    for(int i=0;i<=n-m;i++){
        if(pattern==H1.substringHash(i,m+i-1)) ans++;
    }
    cout<<ans<<endl;
}
 
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
 
    int t = 1;
   // cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}