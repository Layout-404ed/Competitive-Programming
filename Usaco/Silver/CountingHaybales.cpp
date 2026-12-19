// problem: https://usaco.org/index.php?page=viewproblem2&cpid=666
// time complexity: O(n*log n)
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
    
    ifstream fin("haybales.in");
    ofstream fout("haybales.out");

    // input
    int n, q;
    fin >> n >> q;
    v<int> a(n);
    for (int& x: a)
        fin >> x;

    // algo & output
    sort(a.begin(), a.end());

    for (int i = 0; i < q; i++)
    {
        int x, y;
        fin >> x >> y;
        auto i_l = lower_bound(a.begin(), a.end(), x);
        auto i_r = upper_bound(a.begin(), a.end(), y);
        fout << (i_r - i_l) << "\n";
    }

    fin.close();
    fout.close();
    return 0;
}
