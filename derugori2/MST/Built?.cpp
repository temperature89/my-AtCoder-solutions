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

struct Node {
    ll x,y;
    bool operator<(const Node& other) const {
        return x < other.x;
    }
};

// 辺
struct Edge {
    ll from,to;
    ll cost;
    bool operator<(const Edge& other) const{
        return cost < other.cost;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll N;
    cin >> N;
    vector<ll> X(N), Y(N);
    vector<Node> nodes(N);
    rep(i,N){
        ll x,y;
        cin >> x >> y;
        // nodes[i] = {x,y};
        X[i] = x;
        Y[i] = y;
    }
    vector<pair<ll,ll>> X_node(N), Y_node(N);
    rep(i,N) {
        X_node[i] = {X[i], i};
        Y_node[i] = {Y[i], i};
    }
    vector<Edge> edges(0); // 最小全域木の辺の候補
    sort(all(X_node));
    sort(all(Y_node));
    dprint(X_node);
    dprint(Y_node);
    rep(i,N-1){
        Edge x = {X_node[i].second, X_node[i+1].second, abs(X[X_node[i].second] - X[X_node[i+1].second])};
        Edge y = {Y_node[i].second, Y_node[i+1].second, abs(Y[Y_node[i].second] - Y[Y_node[i+1].second])};
        edges.PB(x);
        edges.PB(y);
    }

    // rep(i,2*(N-1)){
    //     cout << "Edge(" << edges[i].from << "," << edges[i].to << "," << edges[i].cost << ")" << endl;
    // }

    dsu uf(N); // 木のためのunion-find
    sort(all(edges));
    vector<Edge> graph(0);
    // 最小全域木の構成
    rep(i,2*(N-1)){
        // cout << "Edge(" << edges[i].from << "," << edges[i].to << "," << edges[i].cost << ")" << endl;
        ll u,v;
        u = edges[i].from;
        v = edges[i].to;
        if (!uf.same(u,v)) {
            graph.PB(edges[i]);
            uf.merge(u,v);
        }
    }
    ll ans = 0;
    rep(i,N-1){
        ans +=  graph[i].cost;
    }
    cout << ans << endl;

    return 0;
}