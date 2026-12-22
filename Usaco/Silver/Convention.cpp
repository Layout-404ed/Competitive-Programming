// problem: https://usaco.org/index.php?page=viewproblem2&cpid=858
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
    
    ifstream fin("convention.in");
    ofstream fout("convention.out");

    // input
    int n, m, c;
    fin >> n >> m >> c;
    vector<int> a(n);
    for(int& i: a)
        fin >> i;

    // algo
    sort(a.begin(), a.end());

    int l = 0, h = a.back() - a.front(), x = h;
    while (l <= h)
    {
        int mid = l + (h - l) / 2;
        int b = 1;
        int f_t = a[0];
        int cnt = 1;

        for (int i = 1; i < n; ++i)
        {
            if (cnt == c || a[i] - f_t > mid) {
                ++b;
                f_t = a[i];
                cnt = 1;
            } else
                ++cnt;
        }

        if (b <= m) {
            x = mid;
            h = mid - 1;
        } else
            l = mid + 1;
    }

    // output
    fout << x << '\n';

    fin.close();
    fout.close();
    return 0;
}
