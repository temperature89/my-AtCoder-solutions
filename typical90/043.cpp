// #define DEBUG true  // DEBUG=trueのときデバッグ表示ON
#define DEBUG false

#include <bits/stdc++.h>
using namespace std;
#include <atcoder/all>
using namespace atcoder;
// #include <boost/multiprecision/cpp_int.hpp>  //遅いけど実装が楽になるかも

using ll = long long;
using ull = unsigned long long;
using ll2 = pair<ll, ll>;
using ll3 = tuple<ll, ll, ll>;
using ll4 = tuple<ll, ll, ll, ll>;
using ll5 = tuple<ll, ll, ll, ll, ll>;

// using boost::multiprecision::cpp_int;  // 遅いけど実装が楽になるかも
using LL = __int128_t;
using LL2 = pair<LL, LL>;

#define rep(i, k) for (ll i = 0; i < (ll)(k); i++)
#define repR(i, k) for (ll i = k - 1; i >= 0; i--)
#define rep2(i, l, r) for (ll i = l; i < (ll)(r); i++)
#define repR2(i, l, r) for (ll i = r - 1; i >= l; i--)
#define all(v) v.begin(), v.end()
#define PB push_back
#define INP(X) rep(zzz, X.size()) cin >> X[zzz]
#define INP2(X, Y) rep(zzz, X.size()) cin >> X[zzz] >> Y[zzz]
#define INP3(X, Y, Z) rep(zzz, X.size()) cin >> X[zzz] >> Y[zzz] >> Z[zzz]
#define INP4(X, Y, Z, W) \
    rep(zzz, X.size()) cin >> X[zzz] >> Y[zzz] >> Z[zzz] >> W[zzz]
#define DEC(X) rep(zzz, X.size()) X[zzz]--

const ll INF = 2e18;  // INF+INFがオーバフローしない程度の大きい値
void answer(bool res) {
    if (res)
        cout << "Yes\n";
    else
        cout << "No\n";
}

template <typename T>
void printV(T A) {
    for (auto a : A) {
        cout << a << " ";
    }
    cout << endl;
}

// pairの出力用 (vectorの中にpairが入っている場合などに便利)
template <typename T, typename U>
ostream& operator<<(ostream& os, const pair<T, U>& p) {
    os << "(" << p.first << ", " << p.second << ")";
    return os;
}

// vectorの出力用
template <typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (size_t i = 0; i < v.size(); i++) {
        os << v[i] << (i == v.size() - 1 ? "" : " ");
    }
    os << "]";
    return os;
}

template <typename... Args>
void dprint(Args... args) {
    if (!DEBUG) return; // デバッグOFF時は何もしない

    if constexpr (sizeof...(args) > 0) {
        int i = 0;
        int size = sizeof...(args);
        // 最後の要素以外は直後に "," を出力する
        ((cout << args << (++i < size ? "," : "")), ...);
    }
    cout << endl; // 最後に改行
}

const vector<ll> dx = {1, 0, -1, 0};
const vector<ll> dy = {0, 1, 0, -1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll H,W,rs,cs,rt,ct;
    cin >> H >> W >> rs >> cs >> rt >> ct;
    vector<string> maze(H);
    vector<vector<vector<ll>>> dist(H,vector<vector<ll>>(W,vector<ll>(4,INF)));
    rs--;cs--;rt--;ct--;
    rep(i,H) {
        cin >> maze[i];
    }

    deque<ll3> dq;
    rep(dir, 4) {
        dist[rs][cs][dir] = 0;
        dq.push_back({rs, cs, dir});
    }

    while (!dq.empty()) {
        auto [y,x,d] = dq.front();
        dq.pop_front();
        rep(i,4) {
            ll x2 = x + dx[i];
            ll y2 = y + dy[i];

            if (y2 < 0 || y2 >= H || x2 < 0 || x2 >= W) continue;
            if (maze[y2][x2] == '#') continue;
            ll cost = (d == i ? 0 : 1);
            if (dist[y][x][d] + cost < dist[y2][x2][i]) {
                dist[y2][x2][i] = dist[y][x][d] + cost;
                if (cost == 0) {
                   dq.push_front({y2, x2, i});
               } else {
                   dq.push_back({y2, x2, i});
               }
            }
        }
    }
    ll ans = INF;
    rep(dir, 4) {
        ans = min(ans, dist[rt][ct][dir]);
    }
    cout << ans << endl;

    return 0;
}