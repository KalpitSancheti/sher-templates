/*
* Author: kalpitdon7
* Created: 2025.03.08 20:39:31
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
int getRandomNumber(int lower, int upper) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(lower, upper);
    return dist(gen);
}
void solve(){
    cout<<getRandomNumber(1e8,1e9)<<endl;
     
}
signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int tc=1;
    // cin >> tc;
    while(tc--){
        solve();
    }
    return 0;
}