#include <bits/stdc++.h>
using namespace std;
#define int long long
#define nl '\n'
#define rep(i,a,b) for(int i=a;i<b;i++)

//================ Segment Tree ================
// change ONLY: node, identity(), makeLeaf(), merge(), applyNode()
struct node{
    int sum, mx;
};

//doesn't affect merge -> returned when completely outside
node identity(){
    return {0, LLONG_MIN};
}

//leaf node from a single value
node makeLeaf(int val){
    return {val, val};
}

//combine left and right child
node merge(node L, node R){
    node res;
    res.sum = L.sum+R.sum;
    res.mx = max(L.mx, R.mx);
    return res;
}

struct SegTree{
    int n;
    vector<node> seg;
    vector<int> lazy;//pending update for children (seg[idx] itself is already updated)

    SegTree(int _n){
        n = _n;
        seg.assign(4*n, identity());
        lazy.assign(4*n, 0);
    }

    //apply "add val to every element of [l,r]" on this node
    void applyNode(int idx, int l, int r, int val){
        seg[idx].sum += (r-l+1)*val;
        seg[idx].mx += val;
        lazy[idx] += val;//children still need it
    }

    //push pending laziness to children
    void push(int idx, int l, int r){
        if(lazy[idx]!=0 && l!=r){
            int mid = l+(r-l)/2;
            applyNode(2*idx+1, l, mid, lazy[idx]);
            applyNode(2*idx+2, mid+1, r, lazy[idx]);
        }
        lazy[idx]=0;
    }

    void build(int idx, int l, int r, vector<int> &a){
        lazy[idx]=0;
        if(l==r){
            seg[idx]=makeLeaf(a[l]);
            return;
        }
        int mid = l+(r-l)/2;
        build(2*idx+1, l, mid, a);//left child
        build(2*idx+2, mid+1, r, a);//right child
        seg[idx]=merge(seg[2*idx+1], seg[2*idx+2]);
    }

    //set leaf at pos to v
    void pointSet(int idx, int l, int r, int pos, node v){
        if(l==r){
            seg[idx]=v;
            return;
        }
        push(idx, l, r);
        int mid = l+(r-l)/2;
        if(pos<=mid) pointSet(2*idx+1, l, mid, pos, v);
        else pointSet(2*idx+2, mid+1, r, pos, v);
        seg[idx]=merge(seg[2*idx+1], seg[2*idx+2]);
    }

    //add val to [ql,qr]
    void rangeUpdate(int idx, int l, int r, int ql, int qr, int val){
        if(l>qr || r<ql) return;//completely outside
        if(l>=ql && r<=qr){
            applyNode(idx, l, r, val);//completely inside
            return;
        }
        push(idx, l, r);//overlapping
        int mid = l+(r-l)/2;
        rangeUpdate(2*idx+1, l, mid, ql, qr, val);
        rangeUpdate(2*idx+2, mid+1, r, ql, qr, val);
        seg[idx]=merge(seg[2*idx+1], seg[2*idx+2]);
    }

    node query(int idx, int l, int r, int ql, int qr){
        if(l>qr || r<ql) return identity();//completely outside
        if(l>=ql && r<=qr) return seg[idx];//completely inside
        push(idx, l, r);
        int mid = l+(r-l)/2;
        return merge(query(2*idx+1, l, mid, ql, qr),
                     query(2*idx+2, mid+1, r, ql, qr));
    }

    void build(vector<int> &a){ build(0, 0, n-1, a); }
    void pointUpdate(int pos, int val){ pointSet(0, 0, n-1, pos, makeLeaf(val)); }//set a[pos] = val
    void pointSet(int pos, node v){ pointSet(0, 0, n-1, pos, v); }
    void rangeUpdate(int l, int r, int val){ rangeUpdate(0, 0, n-1, l, r, val); }
    node query(int l, int r){ return query(0, 0, n-1, l, r); }
};

//================ Code starts here ================
void solve()
{
  int n;
  cin >>n;
  vector<int> a(n);
  rep(i,0,n){
    cin>>a[i];
  }
  SegTree st(n);
  st.build(a);
  int q;
  cin >>q;
  while(q--){
    int type;
    cin >>type;
    if(type==1){//add val to [l,r]
        int l,r,val;
        cin >>l>>r>>val;
        l--,r--;//0 based
        st.rangeUpdate(l,r,val);
    }
    else if(type==2){//set a[pos]=val
        int pos,val;
        cin >>pos>>val;
        pos--;
        st.pointUpdate(pos,val);
    }
    else{//sum and max of [l,r]
        int l,r;
        cin >>l>>r;
        l--,r--;
        node ans = st.query(l,r);
        cout<<ans.sum<<" "<<ans.mx<<nl;
    }
  }
}

signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  solve();
  return 0;
}
