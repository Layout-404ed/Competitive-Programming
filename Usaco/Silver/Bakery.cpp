// problem: https://usaco.org/index.php?page=viewproblem2&cpid=1302
// time complexity: O(T * N * log(tC + tM))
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
    
    // input
    int t;
    cin >> t;
    while(t--)
    {
        int n;
        ll tc, tm;
        cin >> n >> tc >> tm;
        vector<ll> a(n), b(n), c(n);
        for(int i = 0; i < n; ++i)
            cin >> a[i] >> b[i] >> c[i];

        // algo
        ll l = 0, h = tc + tm - 2, x = h;
        while(l <= h)
        {
            ll m = l + (h - l) / 2;
            ll s = tc + tm - m;
            ll lo = max(1LL, s - tm);
            ll hi = min(tc, s - 1);
            bool k = true;

            for(int i = 0; i < n; ++i)
            {
                ll d = a[i] - b[i];
                ll rhs = c[i] - b[i] * s;
                
                if(d == 0){
                    if (rhs < 0) {
                        k = false;
                        break;
                    }
                }else if(d > 0) {
                    ll q = rhs / d - (rhs % d < 0);
                    hi = min(hi, q);
                }else{
                    ll num = -rhs, den = -d;
                    ll q = num / den + (num % den > 0);
                    lo = max(lo, q);
                }

                if(lo > hi){
                    k = false;
                    break;
                }
            }

            if(k && lo <= hi){
                x = m;
                h = m - 1;
            }else
                l = m + 1;
        }

        // output
        cout << x << '\n';
    }

    return 0;
}
