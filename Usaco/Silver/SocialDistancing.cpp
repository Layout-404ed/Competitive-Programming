// problem: https://usaco.org/index.php?page=viewproblem2&cpid=1038
// time complexity: O(M log M + M log(max b))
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
    
    ifstream fin("socdist.in");
    ofstream fout("socdist.out");

    // input
    int n, m;
    fin >> n >> m;
    vector<pair<ll, ll>> a(m);
    for (auto& i: a)
        fin >> i.first >> i.second;

    // algo
    sort(a.begin(), a.end());

    ll l = 1;
    ll h = (a.back().second - a.front().first) / (n - 1);
    ll x = 1;
    while (l <= h)
    {
        ll mid = l + (h - l) / 2;
        ll b = a[0].first;
        int c = 0;

        for (const auto& i : a)
        {
            b = max(b, i.first);
            if (b <= i.second) {
                ll t = (i.second - b) / mid + 1;
                if (c + t >= n) {
                    c = n;
                    break;
                }
                c += (int)t;
                b += t * mid;
            }
        }

        if (c >= n) {
            x = mid;
            l = mid + 1;
        } else 
            h = mid - 1;
    }

    // output
    fout << x << '\n';

    fin.close();
    fout.close();
    return 0;
}
