// problem: https://usaco.org/index.php?page=viewproblem2&cpid=738
// time complexity: O(N log N)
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
    ifstream fin("pairup.in");
    ofstream fout("pairup.out");
    
    // input
    int n;
    fin >> n;
    v<pair<ll, ll>> cows(n); // y, x
    for (int i = 0; i < n; i++)
        fin >> cows[i].second >> cows[i].first;

    // algo
    sort(cows.begin(), cows.end());
    int l = 0, r = n - 1;
    ll x = 0;
    while (l <= r)
    {
        x = max(x, cows[l].first + cows[r].first);
        if (l == r) break;
        ll t = min(cows[l].second, cows[r].second);
        cows[l].second -= t;
        cows[r].second -= t;
        if (cows[l].second == 0) l++;
        if (cows[r].second == 0) r--;
    }

    // output
    fout << x << "\n";

    fin.close();
    fout.close();
    return 0;
}
