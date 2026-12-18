// problem: https://usaco.org/index.php?page=viewproblem2&cpid=1470
// time complexity: O(n)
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
    int n;
    cin >> n;
    v<int> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];

    // algo
    ll x = 0;

    for (int i = 1; i <= n; i++)
    {
        if (a[i] == b[i]) {
            ll l = i - 1;
            ll r = n - i;
            x += l * (l + 1) / 2;
            x += r * (r + 1) / 2;
        }
    }

    v<v<int>> A(n + 1), B(n + 1);
    for (int d = 1; d <= (n + 1) / 2; d++)
    {
        A[a[d]].push_back(d);
        B[b[d]].push_back(d);
        int j = n - d + 1;
        if (j != d) {
            A[a[j]].push_back(d);
            B[b[j]].push_back(d);
        }
    }

    for (int c = 1; c <= n; c++)
    {
        if (A[c].empty() || B[c].empty()) continue;
        int q = 0;
        ll B_s = 0;
        int m = (int)B[c].size();
        for (int d : A[c])
        {
            while (q < m && B[c][q] <= d)
            {
                B_s += B[c][q];
                q++;
            }
            x += B_s + (ll)d * (m - q);
        }
    }

    // output
    cout << x << "\n";

    return 0;
}
