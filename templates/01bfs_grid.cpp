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

// 移動方向の定義 (0: 右, 1: 下, 2: 左, 3: 上)
const vector<ll> dx = {1, 0, -1, 0};
const vector<ll> dy = {0, 1, 0, -1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 入力の受け取り (1-indexed -> 0-indexed に変換)
    ll H, W, rs, cs, rt, ct;
    cin >> H >> W >> rs >> cs >> rt >> ct;
    rs--; cs--; rt--; ct--;

    vector<string> maze(H);
    rep(i, H) {
        cin >> maze[i];
    }

    // dist[y][x][dir]: マス (y, x) に向き dir で到達するまでの最小方向転換回数
    // 同じマスでも「どの向きから入ったか」でその後の曲がる回数が変わるため3次元で管理する
    vector<vector<vector<ll>>> dist(H, vector<vector<ll>>(W, vector<ll>(4, INF)));

    // 01-BFS 用の両端キュー（先頭・末尾の両方から O(1) で追加・削除ができる）
    // 要素は {y座標, x座標, 現在の向き}
    deque<ll3> dq;

    // スタート地点では最初どの向きに出発しても方向転換回数は 0
    // 4方向すべてをコスト 0 として初期登録する
    rep(dir, 4) {
        dist[rs][cs][dir] = 0;
        dq.push_back({rs, cs, dir});
    }

    // 01-BFS メインループ（常にキューの先頭には最小コストの状態が並ぶ）
    while (!dq.empty()) {
        auto [y, x, d] = dq.front();
        dprint(x, y, d);
        dq.pop_front();

        // 4方向への移動を試す
        rep(i, 4) {
            ll x2 = x + dx[i];
            ll y2 = y + dy[i];

            // 盤面外や壁('#')には進めない
            if (y2 < 0 || y2 >= H || x2 < 0 || x2 >= W) continue;
            if (maze[y2][x2] == '#') continue;

            // 直進(d == i)ならコスト +0、方向転換(d != i)ならコスト +1
            ll cost = (d == i ? 0 : 1);

            // 既存の記録よりも少ない方向転換回数で到達できる場合のみ更新（緩和）
            // ※ '<=' にするとコスト0のループで無限にキューへ追加されるため必ず '<' にする
            if (dist[y][x][d] + cost < dist[y2][x2][i]) {
                dist[y2][x2][i] = dist[y][x][d] + cost;

                if (cost == 0) {
                    // 直進（コスト0）: 現在の状態と同じ優先度なので「先頭」に割り込ませる
                    dq.push_front({y2, x2, i});
                } else {
                    // 方向転換（コスト1）: コスト0の探索がすべて終わった後に処理したいので「末尾」へ
                    dq.push_back({y2, x2, i});
                }
            }
        }
    }

    // ゴール地点 (rt, ct) へ 4方向のいずれかで到達したときの最小値が答え
    ll ans = INF;
    rep(dir, 4) {
        ans = min(ans, dist[rt][ct][dir]);
    }
    cout << ans << endl;

    return 0;
}