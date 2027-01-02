// problem: https://usaco.org/index.php?page=viewproblem2&cpid=967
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

    ifstream fin("meetings.in");
    ofstream fout("meetings.out");
    
    // input
    int n, l;
    fin >> n >> l;
    vector<pair<int, pair<int, int>>> c(n); // {x, {w, d}}
    ll tot = 0;
    for(int i = 0; i < n; ++i)
    {
        fin >> c[i].second.first >> c[i].first >> c[i].second.second;
        tot += c[i].second.first;
    }

    // algo
    sort(c.begin(), c.end());

    vector<int> lf, rg;
    for(int i = 0; i < n; ++i)
    {
        if(c[i].second.second == -1) lf.push_back(c[i].first);
        else rg.push_back(c[i].first);
    }

    vector<pair<int, int>> ev;
    ev.reserve(n);
    for(int i = 0; i < (int)lf.size(); ++i)
        ev.push_back({lf[i], c[i].second.first});
    for(int i = 0; i < (int)rg.size(); ++i)
        ev.push_back({l - rg[i], c[(int)lf.size() + i].second.first});

    sort(ev.begin(), ev.end());

    ll cur = 0;
    int t = 0;
    for(int i = 0; i < n; ++i)
    {
        cur += ev[i].second;
        if(cur * 2 >= tot)
        {
            t = ev[i].first;
            break;
        }
    }

    ll ans = 0;
    int lo = 0, hi = 0;
    for(int i = 0; i < (int)rg.size(); ++i)
    {
        while(hi < (int)lf.size() && lf[hi] <= rg[i] + 2LL * t) ++hi;
        while(lo < (int)lf.size() && lf[lo] < rg[i]) ++lo;
        ans += hi - lo;
    }

    // output
    fout << ans << '\n';

    fin.close();
    fout.close();
    return 0;
}
