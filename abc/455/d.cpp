#define DEBUG true  // DEBUG=trueのときデバッグ表示ON
// #define DEBUG false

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

// 訪問済み管理用の配列をグローバル、あるいは引数で持たせる
vector<bool> seen;
vector<ll> graph;
vector<ll> mark;

// DFSの関数（再帰）
void dfs_f(ll p, ll u) {
    seen[u] = true; // 訪問したフラグを立てる
    
    // 必要に応じてここで行う処理を書く（例: 頂点uに到着したときの処理）
    // cout << "Visiting: " << u + 1 << "\n";
    
    // 接続している次の頂点を探索
    ll v = graph[u];
    if (seen[v] == false) {
        dfs_f(u, v);                // 再帰的に次の頂点へ
        // if(p != INF) {
            graph[u] = graph[v];
            graph[v] = u;
        // }
        if(p == INF) {
            graph[u] = -1;
        }
    }
}

void dfs_s(ll u, ll m) {
    seen[u] = true; // 訪問したフラグを立てる
    
    // 必要に応じてここで行う処理を書く（例: 頂点uに到着したときの処理）
    // cout << "Visiting: " << u + 1 << "\n";
    
    // 接続している次の頂点を探索
    ll v = graph[u];
    if (seen[v] == false) {
        mark[u] = m;
        dfs_f(v, m);                // 再帰的に次の頂点へ
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll N,Q;
    cin >> N >> Q;
    vector<ll> up(2 * N, -1), down(2 * N, -1);
    rep(i,N) {
        up[N + i] = i, down[i] = N + i;
    }
    while(Q--) {
        ll c,p;
        cin >> c >> p;
        c--;p--;
        ll d = down[c];
        down[c] = p;
        up[p] = c;
        up[d] = -1;
    }
    rep(i,N) {
        ll x = N + i, ans = 0;
        while(up[x] != -1) {
            x = up[x];
            ans++;
        }
        cout << ans << " \n"[i == N - 1];
    }
    // graph.assign(N,-1);
    // seen.assign(N,false);
    // mark.assign(N,0);
    // rep(i,Q) {
    //     ll c,p;
    //     cin >> c >> p;
    //     c--;p--;
    //     graph[c] = p;
    // }
    // rep(i,N) {
    //     dfs_f(INF,i);
    // }
    // dprint(graph);
    // seen.assign(N,false);
    // rep(i,N) {
    //     dfs_s(i,i);
    // }
    // dprint(mark);

    // vector<ll>ans(N,0);
    // rep(i,N){
    //     if(graph[i] == -1) {

    //     }
    // }

// 
    // vector<stack<ll>> field(N);
    // stack<ll> tmp;
    // vector<ll> yama(N);
    // rep(i,N) {
    //     field[i].push(i);
    //     yama[i] = i;
    // }
    // rep(i,Q) {
    //     ll c,p;
    //     cin >> c >> p;
    //     c--;p--;
    //     // 山から取り出す
    //     ll card;
    //     dprint("=========");
    //     dprint("##tmp");
    //     do {
    //         card = field[yama[c]].top(); 
    //         tmp.push(card);
    //         field[yama[c]].pop();
    //         dprint(card);
    //     } while(card != c);
    //     // } while(false);
        
    //     dprint("##field");
    //     while(!tmp.empty()) {
    //         card = tmp.top();
    //         field[yama[p]].push(card);
    //         tmp.pop();
    //         yama[card] = yama[p];
    //         dprint(card);
    //     }
    //     dprint(yama);
    // }
    // rep(i,N) {
    //     cout << field[i].size() << " ";
    // }
    return 0;
}