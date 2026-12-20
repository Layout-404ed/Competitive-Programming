// problem: https://usaco.org/index.php?page=viewproblem2&cpid=1303
// time complexity: O((n) log n)
// i/o: stdio
#include "bits/stdc++.h"
using namespace std;
using ll = long long;
template<typename T>
using v = vector<T>;
#define dbg(v) cout << "Line(" << __LINE__ << ") -> " << #v << " = " << (v) << endl;

struct Event {
    ll x, y, t;
};

bool can_reach(const Event& a, const Event& b) {
    ll dx = a.x - b.x;
    ll dy = a.y - b.y;
    ll dt = a.t - b.t;
    return dx * dx + dy * dy <= dt * dt;
}

int main(void)
{
	ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    // input
    int g, n;
    cin >> g >> n;
    v<Event> grazings(g);
    for (int i = 0; i < g; ++i) {
        cin >> grazings[i].x >> grazings[i].y >> grazings[i].t;
    }

    // algo
    sort(grazings.begin(), grazings.end(), [](const Event& a, const Event& b) {
        return a.t < b.t;
    });

    int innocent = 0;
    for (int i = 0; i < n; ++i) {
        Event alibi;
        cin >> alibi.x >> alibi.y >> alibi.t;

        auto it = lower_bound(grazings.begin(), grazings.end(), alibi.t, [](const Event& e, ll t) {
            return e.t < t;
        });

        bool possible = true;
        if (it != grazings.end() && !can_reach(alibi, *it)) {
            possible = false;
        }
        if (it != grazings.begin() && !can_reach(*prev(it), alibi)) {
            possible = false;
        }

        if (!possible) {
            ++innocent;
        }
    }

    // output
    cout << innocent << '\n';

    return 0;
}
