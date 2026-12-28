// problem: https://usaco.org/index.php?page=viewproblem2&cpid=786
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
    
    ifstream fin("lifeguards.in");
    ofstream fout("lifeguards.out");

    // input
    int n;
    fin >> n;
    vector<pair<int, int>> a;
    a.reserve(2 * n);
    for (int i = 0; i < n; ++i)
    {
        int l, r;
        fin >> l >> r;
        a.push_back({l, i});
        a.push_back({r, i});
    }

    // algo
    sort(a.begin(), a.end());

    set<int> s;
    vector<ll> l(n, 0);
    ll sum = 0;
    int p = 0;
    for (const auto& [t, id] : a)
    {
        if (!s.empty())
        {
            ll dt = t - p;
            sum += dt;
            if (s.size() == 1)
                l[*s.begin()] += dt;
        }

        if (s.count(id))
            s.erase(id);
        else
            s.insert(id);

        p = t;
    }

    int m = l[0];
    for(int a: l)
        if(a < m) m = a;
    ll x = sum - m;

    // output
    fout << x << '\n';

    fin.close();
    fout.close();
    
    return 0;
}
