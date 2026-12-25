// problem: https://usaco.org/index.php?page=viewproblem2&cpid=991
// time complexity: O(sqrt(N) log N)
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
    
    ifstream fin("loan.in");
    ofstream fout("loan.out");

    // input
    ll n, k, m;
    fin >> n >> k >> m;

    // algo
    ll l = 1, h = n / m, ans = 1;
    while (l <= h) {
        ll mid = l + (h - l) / 2;
        ll rem_milk = n;
        ll rem_days = k;

        while (rem_days > 0 && rem_milk > 0) {
            ll y = rem_milk / mid;
            if (y <= m) {
                if (rem_days >= (rem_milk + m - 1) / m) {
                    rem_milk = 0;
                }
                break;
            }
            ll left = rem_milk - mid * y;
            ll days = (left < y) ? 1 : (left / y + 1);
            if (days > rem_days) {
                days = rem_days;
            }
            rem_milk -= days * y;
            rem_days -= days;
        }

        if (rem_milk <= 0) {
            ans = mid;
            l = mid + 1;
        } else {
            h = mid - 1;
        }
    }

    // output
    fout << ans << '\n';

    fin.close();
    fout.close();
    return 0;
}
