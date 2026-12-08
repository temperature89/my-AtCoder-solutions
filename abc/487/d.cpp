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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 入力の読み込み
    ll N, M;
    cin >> N >> M;

    // スタンプのマス集合 S と、目標のマス集合 T を {r, c} のペアで保持
    vector<ll2> S(N), T(M);
    rep(i, N) cin >> S[i].first >> S[i].second;
    rep(i, M) cin >> T[i].first >> T[i].second;

    // 1. 辞書順（行 r の昇順 → 列 c の昇順）にソート
    sort(all(S));
    sort(all(T));

    // 2. 2つのスタンプの平行移動量 (kr, kc) を決定する
    // 1つ目: T の先頭（最小マス）に S の先頭を合わせる
    ll k1_r = T[0].first - S[0].first;
    ll k1_c = T[0].second - S[0].second;

    // 2つ目: T の末尾（最大マス）に S の末尾を合わせる
    ll k2_r = T[M - 1].first - S[N - 1].first;
    ll k2_c = T[M - 1].second - S[N - 1].second;

    dprint(k1_r, k1_c, k2_r, k2_c);

    // 3. 実際に2つのスタンプを押したときに塗られるマス集合を作成
    vector<ll2> painted;
    painted.reserve(2 * N);
    rep(i, N) {
        painted.PB({S[i].first + k1_r, S[i].second + k1_c});
        painted.PB({S[i].first + k2_r, S[i].second + k2_c});
    }

    // 重複を取り除いてソートし、集合として T と一致するか比較
    sort(all(painted));
    painted.erase(unique(all(painted)), painted.end());

    // 4. 結果の出力
    if (painted == T) {
        // answer(true);
        cout << 2 << "\n";
        cout << k1_r << " " << k1_c << "\n";
        cout << k2_r << " " << k2_c << "\n";
    } else {
        cout << -1 << endl;;
    }

    return 0;
}