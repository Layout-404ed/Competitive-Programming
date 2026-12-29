// problem: https://usaco.org/index.php?page=viewproblem2&cpid=787
// time complexity: O(n log n)
// i/o: filio
#include "bits/stdc++.h"
using namespace std;
using ll = long long;
template<typename T>
using v = vector<T>;
#define dbg(v) cout << "Line(" << __LINE__ << ") -> " << #v << " = " << (v) << endl;

int main(void)
{
	ios_base::sync_with_stdio(false); cin.tie(NULL);
    ifstream fin("rental.in");
    ofstream fout("rental.out");
    
    // input
    int n, m, r;
    fin >> n >> m >> r;
    vector<int> c(n);
    for(int i = 0; i < n; ++i)
        fin >> c[i];

    vector<pair<int, int>> s(m);
    for(int i = 0; i < m; ++i)
        fin >> s[i].second >> s[i].first;

    vector<int> rt(r);
    for(int i = 0; i < r; ++i)
        fin >> rt[i];

    // algo
    sort(c.rbegin(), c.rend());
    sort(s.rbegin(), s.rend());
    sort(rt.rbegin(), rt.rend());

    vector<ll> mk(n + 1, 0);
    int j = 0;
    ll sm = 0;
    for(int i = 0; i < n; ++i)
    {
        int r = c[i];
        while(r > 0 && j < m)
        {
            int take = r < s[j].second ? r : s[j].second;
            sm += 1LL * take * s[j].first;
            r -= take;
            s[j].second -= take;
            if(!s[j].second) ++j;
        }
        mk[i + 1] = sm;
    }

    vector<ll> re(n + 1, 0);
    for(int i = 0; i < n; ++i)
        re[i + 1] = re[i] + (i < r ? rt[i] : 0);

    ll x = 0;
    for(int k = 0; k <= n; ++k)
    {
        ll cur = mk[k] + re[n - k];
        x = cur > x ? cur : x;
    }

    // output
    fout << x << '\n';

    fin.close();
    fout.close();

    return 0;
}
