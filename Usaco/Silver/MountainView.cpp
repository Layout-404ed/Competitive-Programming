// problem: https://usaco.org/index.php?page=viewproblem2&cpid=896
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

    ifstream fin("mountains.in");
    ofstream fout("mountains.out");
    
    // input
    int n;
    fin >> n;
    vector<pair<ll, ll>> a(n);
    for(int i = 0; i < n; ++i)
    {
        ll x, y;
        fin >> x >> y;
        a[i] = {x - y, x + y};
    }

    // algo
    sort(a.begin(), a.end(), [](pair<ll, ll>& p, pair<ll, ll>& q) {
        return p.first != q.first ? p.first < q.first : p.second > q.second;
    });

    ll mx = LLONG_MIN;
    int ans = 0;
    for(int i = 0; i < n; ++i)
        if(a[i].second > mx) mx = a[i].second, ++ans;

    // output
    fout << ans << '\n';

    fin.close();
    fout.close();

    return 0;
}
