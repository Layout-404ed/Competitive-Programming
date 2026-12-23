// problem: https://usaco.org/index.php?page=viewproblem2&cpid=594
// time complexity: O(N log N + N log(max x))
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
    
    ifstream fin("angry.in");
    ofstream fout("angry.out");

    // input
    int n, k;
    fin >> n >> k;
    vector<int> a(n);
    for(int& i: a)
        fin >> i;

    // algo
    sort(a.begin(), a.end());

    int l = 0, h = (a.back() - a.front() + 1) / 2, x = h;
    while (l <= h)
    {
        int m = l + (h - l) / 2;
        int c = 1;
        int s = a[0];

        for (int i = 1; i < n; ++i)
        {
            if ((ll)a[i] - s > 2LL * m) {
                ++c;
                s = a[i];
            }
        }

        if (c <= k) {
            x = m;
            h = m - 1;
        } else
            l = m + 1;
    }

    // output
    fout << x << '\n';

    fin.close();
    fout.close();
    return 0;
}
