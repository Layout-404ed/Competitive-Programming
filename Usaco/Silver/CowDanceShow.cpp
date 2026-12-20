// problem: https://usaco.org/index.php?page=viewproblem2&cpid=690
// time complexity: O(n log^2 n)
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
    
    ifstream fin("cowdance.in");
    ofstream fout("cowdance.out");

    // input
    int n, t;
    fin >> n >> t;
    vector<int> d(n);
    for (int i = 0; i < n; ++i)
        fin >> d[i];

    // algo
    int l = 1, h = n, x = n;
    while (l <= h) {
        int m = l + (h - l) / 2;
        map<int, int> c;
        int r = 0;
        bool b = true;

        for (int i = 0; i < m; ++i) {
            if (d[i] > t) {
                b = false;
                break;
            }
            c[d[i]]++;
            r = max(r, d[i]);
        }

        if (b) {
            for (int i = m; i < n; ++i) {
                int e = c.begin()->first;
                if (--c.begin()->second == 0) {
                    c.erase(c.begin());
                }
                int f = e + d[i];
                if (f > t) {
                    b = false;
                    break;
                }
                c[f]++;
                r = max(r, f);
            }
        }

        if (b && r <= t) {
            x = m;
            h = m - 1;
        } else {
            l = m + 1;
        }
    }

    // output
    fout << x << '\n';

    fin.close();
    fout.close();
    return 0;
}
