// problem: https://usaco.org/index.php?page=viewproblem2&cpid=1015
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

    ifstream fin("triangles.in");
    ofstream fout("triangles.out");
    
    // input
    int n;
    fin >> n;
    vector<int> x(n), y(n), ord(n);
    for(int i = 0; i < n; ++i)
    {
        fin >> x[i] >> y[i];
        ord[i] = i;
    }

    // algo
    const ll MOD = 1000000007;
    vector<ll> sx(n, 0), sy(n, 0);

    // group y, sort x
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        return y[a] != y[b] ? y[a] < y[b] : x[a] < x[b];
    });
    for(int l = 0; l < n; )
    {
        int r = l;
        while(r < n && y[ord[r]] == y[ord[l]]) ++r;

        ll s = 0;
        for(int i = l; i < r; ++i)
            s += x[ord[i]] - x[ord[l]];
        sx[ord[l]] = s;

        for(int i = l + 1; i < r; ++i)
        {
            ll d = x[ord[i]] - x[ord[i - 1]];
            s += 1LL * (2 * (i - l) - (r - l)) * d;
            sx[ord[i]] = s;
        }
        l = r;
    }

    // group x, sort y
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        return x[a] != x[b] ? x[a] < x[b] : y[a] < y[b];
    });
    
    for(int l = 0; l < n; )
    {
        int r = l;
        while(r < n && x[ord[r]] == x[ord[l]]) ++r;

        ll s = 0;
        for(int i = l; i < r; ++i)
            s += y[ord[i]] - y[ord[l]];
        sy[ord[l]] = s;

        for(int i = l + 1; i < r; ++i)
        {
            ll d = y[ord[i]] - y[ord[i - 1]];
            s += 1LL * (2 * (i - l) - (r - l)) * d;
            sy[ord[i]] = s;
        }
        l = r;
    }

    ll ans = 0;
    for(int i = 0; i < n; ++i)
        ans = (ans + (sx[i] % MOD) * (sy[i] % MOD)) % MOD;

    // output
    fout << ans << '\n';

    fin.close();
    fout.close();

    return 0;
}
