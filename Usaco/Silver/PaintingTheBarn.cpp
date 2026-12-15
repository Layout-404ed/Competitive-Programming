// problem: https://usaco.org/index.php?page=viewproblem2&cpid=919
// time complexity: O(n)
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
    ifstream fin("paintbarn.in");
    ofstream fout("paintbarn.out");
    
    // input
    int n, k;
    fin >> n >> k;

    v<v<int>> d(1001, v<int>(1001, 0));
    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        fin >> x1 >> y1 >> x2 >> y2;
        d[x1][y1]++;
        d[x2][y1]--;
        d[x1][y2]--;
        d[x2][y2]++;
    }

    // algo
    int x = 0;
    for (int i = 0; i < 1000; i++) {
        for (int y = 0; y < 1000; y++) {
            if (i > 0) d[i][y] += d[i - 1][y];
            if (y > 0) d[i][y] += d[i][y - 1];
            if (i > 0 && y > 0) d[i][y] -= d[i - 1][y - 1];

            if (d[i][y] == k) {
                x++;
            }
        }
    }

    // output
    fout << x << "\n";

    fin.close();
    fout.close();
    return 0;
}
