/*
* Author: kalpitdon7
* Created: 2025.01.15 11:51:56
*/
/*
  _  __    _    _     ____ ___ _____   ____   ___  _   _ 
 | |/ /   / \  | |   |  _ \_ _|_   _| |  _ \ / _ \| \ | |
 | ' /   / _ \ | |   | |_) | |  | |   | | | | | | |  \| |
 | . \  / ___ \| |___|  __/| |  | |   | |_| | |_| | |\  |
 |_|\_\/_/   \_\_____|_|  |___| |_|   |____/ \___/|_| \_|
*/

#include <bits/stdc++.h>
using namespace std;
#define int long long int



class UnionFind
{
    private: vector<int> p, rank;
    public:
 
        UnionFind(int n)
        {
            rank.assign(n,0); p.assign(n,0);
            iota(p.begin(),p.end(),0);
        }
 
        int findSet(int i){ return (p[i] == i) ? i : p[i] = findSet(p[i]);}
 
        bool isSameSet(int i, int j){ return findSet(i) == findSet(j);}
 
        void unionSet(int i, int j)
        {
            if(!isSameSet(i,j))
            {
                int x = findSet(i), y = findSet(j);
                if(rank[x] > rank[y]) p[y] = x;
                else 
                {
                    p[x] = y;
                    if(rank[x] == rank[y]) rank[y]++;
                }
            }
        }
};




void solve(){
     
}
signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int tc=1;
    cin >> tc;
    while(tc--){
        solve();
    }
    return 0;
}