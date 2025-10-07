// lazy generic segmet tree
template<typename Node, typename Update>
struct lazysgt {
    vector<Node> tree;
    vector<bool> lazy;
    vector<Update> updates;
    vector<int> arr; 
    int n;
    int s;
    lazysgt(int a_len, vector<int> &a) { 
        arr = a;
        n = a_len;
        s = 1;
        while(s < 2 * n){
            s = s << 1;
        }
        tree.resize(s, Node());
        lazy.resize(s, false);
        updates.resize(s, Update());
 
        build(0, n - 1, 1);
    }
    void build(int start, int end, int index) { // Never change this
        if (start == end)   {
            tree[index] = Node(arr[start]);
            return;
        }
        int mid = (start + end) / 2;
        build(start, mid, 2 * index);
        build(mid + 1, end, 2 * index + 1);
        tree[index].merge(tree[2 * index], tree[2 * index + 1]);
    }
    void pushdown(int index, int start, int end){
        if(lazy[index]){
            int mid = (start + end) / 2;
            apply(2 * index, start, mid, updates[index]);
            apply(2 * index + 1, mid + 1, end, updates[index]);
            updates[index] = Update();
            lazy[index] = 0;
        }
    }
    void apply(int index, int start, int end, Update& u){
        if(start != end){
            lazy[index] = 1;
            updates[index].combine(u, start, end);
        }
        u.apply(tree[index], start, end);
    }
    void update(int start, int end, int index, int left, int right, Update& u) {  // Never Change this
        if(start > right || end < left)
            return;
        if(start >= left && end <= right){
            apply(index, start, end, u);
            return;
        }
        pushdown(index, start, end);
        int mid = (start + end) / 2;
        update(start, mid, 2 * index, left, right, u);
        update(mid + 1, end, 2 * index + 1, left, right, u);
        tree[index].merge(tree[2 * index], tree[2 * index + 1]);
    }
    Node query(int start, int end, int index, int left, int right) { // Never change this
        if (start > right || end < left)
            return Node();
        if (start >= left && end <= right){
            pushdown(index, start, end);
            return tree[index];
        }
        pushdown(index, start, end);
        int mid = (start + end) / 2;
        Node l, r, ans;
        l = query(start, mid, 2 * index, left, right);
        r = query(mid + 1, end, 2 * index + 1, left, right);
        ans.merge(l, r);
        return ans;
    }
    void make_update(int left, int right, int val) {  
        Update new_update = Update(val); // may change
        update(0, n - 1, 1, left, right, new_update);
    }
    Node make_query(int left, int right) {
        return query(0, n - 1, 1, left, right);
    }
};
 
struct Node1 {
    int sum; 
    int x;
    int mx;
    Node1() { // Identity element
        sum = 0; 
        x=0;   // may change
        mx=0;
    }
    Node1(int p1) {  // Actual Node
        sum = p1;
        x=p1;
        mx=sum-x; // may change
    }
    void merge(Node1 &l, Node1 &r) { // Merge two child nodes
        sum = (l.sum+r.sum);  // may change
        x=(l.x)^r.x;
        mx=max(max((l.mx),(r.mx)),sum-x);
    }
};
 
struct Update1 {
    int sum; 
    int x;
    Update1(){ // Identity update
        sum = 0;
        x=0;
    }
    Update1(int val1) { // Actual Update
        sum = val1;
    }
    void apply(Node1 &a, int start, int end) { // apply update to given node
        a.sum -=(sum*(end-start+1)); // may change
        if(end-start+1) a.x^=x;
        
    }
    void combine(Update1& new_update, int start, int end){
        sum+=new_update.sum;
        x^=new_update.x;

    }
};
 
 
 
void solve() {
    int n;
    cin>>n;
    int m;
    cin>>m;
    vector<int> arr(n,0);
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
    lazysgt<Node1,Update1> sgt(n,arr);
    while(m--){
        int type;
        cin>>type;
        if(type==2){
            int k;
            cin>>k;
            k--;
            cout<<sgt.make_query(k,k).val<<endl;
 
        }
        else{
            int l,r,v;
            cin>>l>>r>>v; --l; --r;
            sgt.make_update(l,r,v);
            
        }
    }
    
    
}
 
signed main() {
   dhoom;
   #ifdef LOCAL 
      freopen("input.txt", "r", stdin);
      freopen("output.txt", "w", stdout);
      freopen("Error.txt", "w", stderr);
   #endif
 
   auto start = high_resolution_clock::now(); 
  
   int tc = 1;
  // cin >> tc;
 
   for(int tc_i=1;tc_i<=tc;tc_i++) {
      
       solve();
   }
 
   auto stop = high_resolution_clock::now(); 
   auto duration = duration_cast<milliseconds>(stop - start); 
 
   cerr << "Time: " << duration.count() << " ms" << endl;
 
   return 0;
}