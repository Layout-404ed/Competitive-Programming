// problem: https://usaco.org/index.php?page=viewproblem2&cpid=1063
// time complexity: O(N^2)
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
    v<pair<int, int>> a(n);
    for (int i = 0; i < n; ++i)
        cin >> a[i].first >> a[i].second;

    // algo
    sort(a.begin(), a.end(), [](auto p1, auto p2) {
        return p1.second < p2.second;
    });
    for (int i = 0; i < n; ++i)
        a[i].second = i + 1;

    sort(a.begin(), a.end());
    for (int i = 0; i < n; ++i)
        a[i].first = i + 1;

    v<v<int>> p(n + 1, v<int>(n + 1, 0));
    for (int i = 0; i < n; ++i)
        p[a[i].first][a[i].second] = 1;

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            p[i][j] += p[i - 1][j] + p[i][j - 1] - p[i - 1][j - 1];

    ll x = n + 1;
    for (int i = 0; i < n; ++i)
    {
        for (int j = i + 1; j < n; ++j)
        {
            int x1 = a[i].first, x2 = a[j].first;
            int y1 = min(a[i].second, a[j].second);
            int y2 = max(a[i].second, a[j].second);

            int lo = p[x2][y1] - p[x1 - 1][y1];
            int hi = p[x2][n] - p[x1 - 1][n] - p[x2][y2 - 1] + p[x1 - 1][y2 - 1];
            x += 1LL * lo * hi;
        }
    }

    // output
    cout << x << '\n';

    return 0;
}
