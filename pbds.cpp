#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;

template<class T> 
using ordered_set = tree<
    T, 
    null_type, 
    less<T>, 
    rb_tree_tag, 
    tree_order_statistics_node_update
>;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ordered_set<int> s;
    s.insert(10);
    s.insert(1);
    s.insert(7);

    // find_by_order(0) -> iterator to the 0-th smallest element
    // order_of_key(x)  -> number of elements strictly smaller than x
    cout << *s.find_by_order(0) << "\n";     // Should print 1
    cout << s.order_of_key(10) << "\n";      // Should print 2 (since two elements < 10)
    return 0;
}
