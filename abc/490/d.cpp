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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll N,M,Y;
    cin >> N >> M >> Y;
    vector<ll> P(8);
    INP(P);
    vector<ll> picked(0);
    vector<vector<ll2>> G(N,vector<ll2>(0));
    rep(i,M){
        ll u,v,c;
        cin >> u >> v >> c;
        u--;v--;c--;
        G[u].PB({v,c});
        G[v].PB({u,c});
    }
    dprint(G);
    vector<ll> dist(N, -1);
    ll ans = INF;
    for (ll bit = 0; bit < (1 << 8); ++bit) {
        queue<ll> q;
        q.push(0);
        dist.assign(N,-1);
        dist[0] = 0;
        picked.assign(0,0);
        ll price = 0;
        rep(i,8) {
            if (bit & (1 << i)) {
                picked.PB(i);
                price += P[i];
            }
        }
        if(price > Y) continue;
        // dprint(picked,price);
        while (!q.empty()) {
            auto u = q.front();
            q.pop();
            for(auto [v, c] : G[u]) {
                    if(std::ranges::contains(picked, c)) {
                        if(dist[v] == -1) {
                            dprint(u,v,picked);
                            dist[v] = dist[u] + 1;
                            dprint(dist);
                            q.push(v);
                        }
                    }
            }
        }
        // dprint(picked);
        // dprint(dist);
        if(dist[N-1] == -1) continue;
        ans = min(dist[N-1], ans);
    }
    if(ans == INF) cout << -1 << endl;
    else cout << ans << endl;
    return 0;
}