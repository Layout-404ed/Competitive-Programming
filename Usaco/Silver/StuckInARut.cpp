// problem: https://usaco.org/index.php?page=viewproblem2&cpid=1064
// time complexity: O(n^2)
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
    vector<int> x(n), y(n);
    vector<int> ec, nc;
    for(int i = 0; i < n; ++i)
    {
        char d;
        cin >> d >> x[i] >> y[i];
        if(d == 'E') ec.push_back(i);
        else nc.push_back(i);
    }

    // algo
    sort(ec.begin(), ec.end(), [&](int a, int b) {
        return y[a] < y[b];
    });
    sort(nc.begin(), nc.end(), [&](int a, int b) {
        return x[a] < x[b];
    });

    vector<bool> st(n, false);
    vector<int> ans(n, 0);

    for(int e : ec)
    {
        for(int k : nc)
        {
            if(st[e] || st[k]) continue;
            if(x[k] <= x[e] || y[e] <= y[k]) continue;

            int de = x[k] - x[e];
            int dn = y[e] - y[k];

            if(de > dn){
                st[e] = true;
                ans[k] += ans[e] + 1;
            }else if(dn > de){
                st[k] = true;
                ans[e] += ans[k] + 1;
            }
        }
    }

    // output
    for(int i: ans)
        cout << i << '\n';

    return 0;
}
