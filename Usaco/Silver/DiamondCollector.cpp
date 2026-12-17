// problem: https://usaco.org/index.php?page=viewproblem2&cpid=643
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
    ifstream fin("diamond.in");
    ofstream fout("diamond.out");
    
    // input
    int n;
    ll k;
    fin >> n >> k;
    v<ll> a(n);
    for (int i = 0; i < n; i++)
        fin >> a[i];

    // algo
    sort(a.begin(), a.end());

    v<int> t(n);
    int r = 0;
    for (int l = 0; l < n; l++)
    {
        while (r < n && a[r] - a[l] <= k)
            r++;
        t[l] = r - l;
    }

    v<int> m(n + 1, 0);
    for (int i = n - 1; i >= 0; i--)
        m[i] = max(t[i], m[i + 1]);

    int x = 0;
    for (int i = 0; i < n; i++)
        x = max(x, t[i] + m[i + t[i]]);

    // output
    fout << x << "\n";

    fin.close();
    fout.close();
    return 0;
}
