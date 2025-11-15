#include <bits/stdc++.h>

#include "treegenerator.h"

using namespace std;
using namespace tree_generator_by_ouuan;
#define endl "\n"
#define uid(a, b) uniform_int_distribution<int>(a, b)(rng)
set<pair<int, int>> st;
const int nmxv = 1e6;
const int mmxv = 3e6;
const int CAP = 25;
const int EW = 20;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
void myOutputEdge(ostream& os, int u, int pa) {
  os << u + 1 << ' ' << pa + 1 << endl; /* randint(1 , EW) << endl;*/
                                        // st.insert({u + 1, pa + 1});
                                        // st.insert({pa + 1, u + 1});
}

char woo(int x) { return 'a' + x; }
long long binpow(long long a, long long b) {
  long long res = 1;
  while (b > 0) {
    if (b & 1) res = res * a;
    a = a * a;
    b >>= 1;
  }
  return res;
}
char getc(int x) { return 'a' + x; }
int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);
  cout.tie(0);
  int ttc = 1;
  cout << ttc << endl;
  int n, k;
  while (ttc--) {
    n = uniform_int_distribution<int>(10, 10)(rng);
    k = uniform_int_distribution<int>(3, 3)(rng);
    // k = k * 2 + 1;
    cout << n << ' ' << k << endl;
    vector<int> vec;
    for (int i = 2; i <= n; i++) {
      cout << uniform_int_distribution<int>(1, i - 1)(rng) << ' ';
    }
    cout << endl;
    for (int i = 2; i <= n; i++) {
      cout << uniform_int_distribution<int>(1, 15)(rng) << ' ';
    }
    cout << endl;
    for (int i = 1; i <= k; i++) {
      int nibo = uniform_int_distribution<int>(2, n)(rng);
      set<int> st;
      cout << nibo << ' ';
      while ((int)st.size() < nibo) {
        int woo = uniform_int_distribution<int>(1, n)(rng);
        if (st.find(woo) == st.end()) st.insert(woo);
      }
      for (auto x : st) cout << x << ' ';
      cout << endl;
    }
  }
}