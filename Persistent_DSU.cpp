// solve this problem with online query: https://judge.yosupo.jp/problem/persistent_unionfind
#include <bits/stdc++.h>

using namespace std;

void setup()
{
    if (fopen("test.inp", "r"))
    {
        freopen("test.inp", "r", stdin);
        freopen("test.out", "w", stdout);
    }
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

struct NODE
{
    int l = 0, r = 0, par, sz;
} tree[400001 * 20];

struct SEGMENT_TREE
{
    int sz = 1;
    inline int Set(int ind, int l, int r, int x, int new_par, int new_sz)
    {
        if (r < x || x < l)
        {
            return ind;
        }
        tree[sz] = tree[ind];
        ind = sz++;
        if (l == r)
        {
            tree[ind].par = new_par;
            tree[ind].sz = new_sz;
            return ind;
        }
        int m = (l + r) >> 1;
        tree[ind].l = Set(tree[ind].l, l, m, x, new_par, new_sz);
        tree[ind].r = Set(tree[ind].r, m + 1, r, x, new_par, new_sz);
        return ind;
    }
    inline array<int, 3> Get(int ind, int l, int r, int x) // node, par, sz
    {
        if (l == r)
        {
            return {l, tree[ind].par, tree[ind].sz};
        }
        int m = (l + r) >> 1;
        if (x <= m)
        {
            return Get(tree[ind].l, l, m, x);
        }
        return Get(tree[ind].r, m + 1, r, x);
    }
} st;

int n, q;
int root[200001];
array<int, 3> a, b;

inline array<int, 3> Root(int version, int inp)
{
    array<int, 3> temp;
    while (true)
    {
        temp = st.Get(root[version], 0, n - 1, inp);
        if (temp[1] == inp)
        {
            break;
        }
        inp = temp[1];
    }
    return temp;
}

int main()
{
    setup();

    cin >> n >> q;
    for (int i = 0; i < n; ++i)
    {
        root[0] = st.Set(root[0], 0, n - 1, i, i, 1);
    }
    for (int i = 1, t, u, v, k; i <= q; ++i)
    {
        cin >> t >> k >> u >> v;
        k++;
        if (t == 0)
        {
            root[i] = root[k];
            a = Root(k, u);
            b = Root(k, v);
            if (a[0] != b[0])
            {
                if (a[2] < b[2])
                {
                    swap(a, b);
                }
                root[i] = st.Set(root[i], 0, n - 1, a[0], a[1], a[2] + b[2]);
                root[i] = st.Set(root[i], 0, n - 1, b[0], a[0], b[2]);
            }
        }
        else
        {
            a = Root(k, u);
            b = Root(k, v);
            cout << (a[0] == b[0]) << "\n";
        }
    }
    return 0;
}
