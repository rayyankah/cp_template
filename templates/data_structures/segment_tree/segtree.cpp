// segtree<Node> st(a); st.set(i, v); st.modify(i, f); st.query(l, r); st.root(). Node needs merge(a, b), no identity needed
template <class Node>
struct segtree
{
    int n;
    vector<Node> t;
    vi pos;

    segtree(const vector<Node> &a) : n(a.size()), t(4 * a.size()), pos(a.size()) { build(1, 0, n - 1, a); }

    void build(int x, int l, int r, const vector<Node> &a)
    {
        if (l == r)
        {
            t[x] = a[l];
            pos[l] = x;
            return;
        }
        int m = (l + r) / 2;
        build(2 * x, l, m, a);
        build(2 * x + 1, m + 1, r, a);
        t[x] = merge(t[2 * x], t[2 * x + 1]);
    }

    void pull(int x)
    {
        for (x >>= 1; x; x >>= 1)
            t[x] = merge(t[2 * x], t[2 * x + 1]);
    }

    void set(int i, const Node &v)
    {
        t[pos[i]] = v;
        pull(pos[i]);
    }

    template <class F>
    void modify(int i, F f)
    {
        f(t[pos[i]]);
        pull(pos[i]);
    }

    void query(int x, int l, int r, int ql, int qr, Node &res, bool &has)
    {
        if (qr < l || r < ql)
            return;
        if (ql <= l && r <= qr)
        {
            res = has ? merge(res, t[x]) : t[x];
            has = true;
            return;
        }
        int m = (l + r) / 2;
        query(2 * x, l, m, ql, qr, res, has);
        query(2 * x + 1, m + 1, r, ql, qr, res, has);
    }

    Node query(int l, int r)
    {
        Node res{};
        bool has = false;
        query(1, 0, n - 1, l, r, res, has);
        return res;
    }

    Node root() { return t[1]; }
};

struct SumNode
{
    int sum = 0, mn = LLONG_MAX, mx = LLONG_MIN;
};
SumNode merge(const SumNode &a, const SumNode &b)
{
    return {a.sum + b.sum, min(a.mn, b.mn), max(a.mx, b.mx)};
}

struct MaxSubNode
{
    int sum = 0, pre = 0, suf = 0, best = 0;
};
MaxSubNode makeMaxSub(int v) { return {v, v, v, v}; }
MaxSubNode merge(const MaxSubNode &a, const MaxSubNode &b)
{
    return {a.sum + b.sum, max(a.pre, a.sum + b.pre), max(b.suf, b.sum + a.suf), max({a.best, b.best, a.suf + b.pre})};
}

template <int K>
struct DsuNode
{
    array<int, K> p;
    DsuNode() { iota(all(p), 0); }
    int find(int x)
    {
        while (x != p[x])
            x = p[x] = p[p[x]];
        return x;
    }
    void unite(int a, int b)
    {
        a = find(a), b = find(b);
        if (a != b)
            p[b] = a;
    }
};
template <int K>
DsuNode<K> merge(DsuNode<K> a, DsuNode<K> b)
{
    rep(i, 0, K) a.unite(i, b.find(i));
    return a;
}
