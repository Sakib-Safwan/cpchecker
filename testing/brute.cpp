#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
typedef long double ld;

#define endl "\n"
#define all(a) a.begin(), a.end()
#define pb push_back
#define eb emplace_back
#define int long long

// Don't Start typing till you complete the idea.

// Check these things for WA and before submitting
// 1. Did you clear all the global arrays
// 2. Did you checked your <= >= < >
// 3. Did you take the input properly. Did you use break or return while taking
// input?
// 4. Did you divide by 0.
// 5. Check array , vector , etc size
// 6. in the while loop did you miss something that would cause infinite loop?
// 7. Did you save your dp?
// 8. Are you trying to use something after deleting it?
// 9. Did you read the problem statement wrong?
// 10. Did you check the constrains of the problem properly
// 11. Did you checked for smaller cases like 1 , 0 , etc
// 12. Is it something to with overflow?
// 13. Did you initialized all the variables properly?
// 14. Did you use the formulas correctly?

// STRESS TESTING !!!!!! STRESS TESTING !!!!!
// STRESS Testing Not working?
// Stress test for multiple cases?
// Stress test for big inputs?
// Stress test for really small inputs?
// Even then if it doesn't work -> Did you wrote the wrong Brute force code

// Check these things if you are not generating ideas
// 1. Did you try thinking it in reverse?
// 2. Read the problem statement again
// 3. Check the constraints again
// 4. Try smaller cases in notebook and try to expand
// 5. Think about invariants
// 6. Think simpler ideas maybe?
// 7. Think brute force and try to get something out of it.
// 8. Maybe take a deep breath and take a break for few minutes and drink some
// water? :3
const int N = 3e5 + 9;

vector<pair<int, int>> g[N];
int par[N][20], dep[N], sz[N], st[N], en[N], T;
int ase[N], woo[N][20];
void dfs(int u, int pre) {
  par[u][0] = pre;
  dep[u] = dep[pre] + 1;
  sz[u] = 1;
  st[u] = ++T;
  for (int i = 1; i <= 18; i++)
    woo[u][i] = max(woo[u][i - 1], woo[par[u][i - 1]][i - 1]);
  for (int i = 1; i <= 18; i++) par[u][i] = par[par[u][i - 1]][i - 1];
  for (auto [v, w] : g[u]) {
    if (v == pre) continue;
    woo[v][0] = w;
    dfs(v, u);
    sz[u] += sz[v];
  }
  en[u] = T;
}
int lca(int u, int v) {
  if (dep[u] < dep[v]) swap(u, v);
  for (int k = 18; k >= 0; k--)
    if (dep[par[u][k]] >= dep[v]) u = par[u][k];
  if (u == v) return u;
  for (int k = 18; k >= 0; k--)
    if (par[u][k] != par[v][k]) u = par[u][k], v = par[v][k];
  return par[u][0];
}
int kth(int u, int k) {
  for (int i = 0; i <= 18; i++)
    if (k & (1 << i)) u = par[u][i];
  return u;
}
int kth_val(int u, int k) {
  int ret = 0;
  for (int i = 18; i >= 0; i--)
    if (k & (1 << i)) ret = max(ret, woo[u][i]), u = par[u][i];
  return ret;
}
int dist(int u, int v) {
  int lc = lca(u, v);
  return dep[u] + dep[v] - 2 * dep[lc];
}
int isanc(int u, int v) { return (st[u] <= st[v]) && (en[v] <= en[u]); }

struct DSU {
  vector<int> par, rnk, sz;
  int c;
  DSU(int n) : par(n + 1), rnk(n + 1, 0), sz(n + 1), c(n) {
    for (int i = 1; i <= n; ++i) par[i] = i, sz[i] = ase[i];
  }
  int find(int i) { return (par[i] == i ? i : (par[i] = find(par[i]))); }
  bool same(int i, int j) { return find(i) == find(j); }
  int get_size(int i) { return sz[find(i)]; }
  int count() {
    return c;  // connected components
  }
  int merge(int i, int j) {
    if ((i = find(i)) == (j = find(j)))
      return -1;
    else
      --c;
    if (rnk[i] > rnk[j]) swap(i, j);
    par[i] = j;
    sz[j] += sz[i];
    if (rnk[i] == rnk[j]) rnk[j]++;
    return j;
  }
};
vector<pair<int, int>> t[N];

// given specific nodes, construct a compressed directed tree with these
// vertices(if needed some other nodes included) returns the nodes of the tree
// nodes.front() is the root
// t[] is the specific tree
void yo(int u) {
  cout << u << ' ';
  for (auto [v, w] : t[u]) {
    yo(v);
  }
}
ll buildtree(vector<int> v) {
  map<int, int> rref;
  for (auto x : v) {
    ase[x] = 1;
  }
  // sort by entry time
  sort(v.begin(), v.end(), [](int x, int y) { return st[x] < st[y]; });
  // finding all the ancestors, there are few of them
  int s = v.size();
  for (int i = 0; i < s - 1; i++) {
    int lc = lca(v[i], v[i + 1]);
    v.push_back(lc);
  }
  // removing duplicated nodes
  sort(v.begin(), v.end());
  v.erase(unique(v.begin(), v.end()), v.end());
  // again sort by entry time
  sort(v.begin(), v.end(), [](int x, int y) { return st[x] < st[y]; });
  // for (auto x : v) cout << x << ' ';
  // cout << endl;
  int sze = (int)v.size();
  for (auto x : v) rref[x] = (int)rref.size() + 1;
  DSU dsu(sze);
  for (int i = 1; i <= sze; i++) dsu.sz[rref[v[i - 1]]] = ase[v[i - 1]];
  stack<int> st;
  st.push(v[0]);
  vector<array<int, 3>> edges;
  for (int i = 1; i < v.size(); i++) {
    while (!isanc(st.top(), v[i])) st.pop();
    int xdiff = dep[v[i]] - dep[st.top()];
    array<int, 3> tmp = {kth_val(v[i], xdiff), st.top(), v[i]};
    t[st.top()].push_back({v[i], kth_val(v[i], tmp[2])});
    edges.pb(tmp);
    st.push(v[i]);
  }
  // yo(v[0]);
  // cout << endl;
  sort(all(edges));
  ll xans = 0;
  for (auto [w, x, y] : edges) {
    // cout << x << ' ' << y << ' ' << w << ' ';
    x = rref[x], y = rref[y];
    x = dsu.find(x);
    y = dsu.find(y);
    // cout << x << ' ' << y << ' ';
    xans += 1LL * dsu.sz[x] * dsu.sz[y] * w;
    // cout << xans << endl;
    dsu.merge(x, y);
  }
  for (auto x : v) ase[x] = 0;
  return xans;
}

ll ans = -1;
int req;
void dfs3(int u, int p, int mxv) {
  if (u == req) ans = mxv;
  for (auto [x, w] : g[u]) {
    if (x == p) continue;
    dfs3(x, u, max(mxv, w));
  }
}

void GG() {
  int n, q;
  cin >> n >> q;
  for (int i = 2; i <= n; i++) {
    cin >> par[i][0];
  }
  for (int i = 2; i <= n; i++) {
    int w;
    cin >> w;
    g[par[i][0]].pb({i, w});
    g[i].pb({par[i][0], w});
  }
  while (q--) {
    int k;
    cin >> k;
    vector<int> v(k);
    for (int i = 0; i < k; i++) {
      cin >> v[i];
    }
    ll tot = 0;
    for (int i = 0; i < k; i++) {
      for (int j = i + 1; j < k; j++) {
        ans = 0;
        req = v[j];
        dfs3(v[i], 0, 0);
        // cout << v[i] << ' ' << v[j] << ' ' << ans << endl;
        tot += ans;
      }
    }
    cout << tot;
    if (q)
      cout << ' ';
    else
      cout << endl;
  }
  // cout << endl;
}

int32_t main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);
  cout.tie(0);

  int ttc = 1;
  cin >> ttc;
  // int cnt=0;
  while (ttc--) {
    // cout<<"Case "<<++cnt<<": ";
    GG();
  }
}