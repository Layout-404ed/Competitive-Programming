// problem: https://usaco.org/index.php?page=viewproblem2&cpid=1471
// time complexity: O(n*logn)
// i/o: stdio
#include "bits/stdc++.h"
using namespace std;
using ll = long long;
template<typename T>
using v = vector<T>;
#define dbg(v) cout << "Line(" << __LINE__ << ") -> " << #v << " = " << (v) << endl;

int main(void)
{
	ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    int t; cin >> t;
    while(t--)
    {
        int n;
        ll m;
        cin >> n >> m;
        v<ll> c(2 * n);
        for (int i = 0; i < n; ++i)
        {
            ll a;
            cin >> a;
            c[i] = a % m;
        }

        sort(c.begin(), c.begin() + n);
        for (int i = 0; i < n; ++i)
            c[i + n] = c[i] + m;

        v<ll> p(2 * n + 1, 0);
        for (int i = 0; i < 2 * n; ++i)
            p[i + 1] = p[i] + c[i];

        ll x = LLONG_MAX;
        int h = n/2;
        for (int k = 0; k < n; ++k)
        {
            int m = k + h;
            ll med = c[m];
            ll l_c = m - k;
            ll r_c = (k + n - 1) - m;
            ll l_s = p[m] - p[k];
            ll r_s = p[k + n] - p[m + 1];
            ll cost = (l_c * med - l_s) + (r_s - r_c * med);
            x = min(x, cost);
        }

        cout << x << "\n";
    }

    return 0;
}
