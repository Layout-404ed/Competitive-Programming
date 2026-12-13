// problem: https://usaco.org/index.php?page=viewproblem2&cpid=834
// time complexity: O(n*logn)
// i/o: fileio
#include "bits/stdc++.h"
using namespace std;
using ll = long long;
template<typename T>
using v = vector<T>;
#define dbg(v) cout << "Line(" << __LINE__ << ") -> " << #v << " = " << (v) << endl;
int main(void)
{
	ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    ifstream fin("sort.in");
    ofstream fout("sort.out");

    // input
    int n;
    fin >> n;
    v<pair<int, int>> a(n);
    for (int i = 0; i < n; ++i)
    {
        fin >> a[i].first;
        a[i].second = i;
    }

    // algo
    sort(a.begin(), a.end());
    int ans = 0;
    for (int i = 0; i < n; ++i)
        ans = max(ans, a[i].second - i);

    // output
    fout << ans + 1 << "\n";

    return 0;
}
