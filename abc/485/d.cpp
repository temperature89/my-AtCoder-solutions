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
    ll N;
    string S;
    cin >> N >> S;

    ll a_cnt = 0;
    ll b_cnt = 0;
    ll c_cnt = 0;
    ll L = -1;

    // 左端から見て A, B, C がすべて揃う最初の位置 L
    rep(i, N) {
        if (S[i] == 'A') a_cnt++;
        else if (S[i] == 'B') b_cnt++;
        else if (S[i] == 'C') c_cnt++;
        if (a_cnt > 0 && b_cnt > 0 && c_cnt > 0) {
            L = i;
            break;
        }
    }
    if (L == -1) {
        cout << 0 << endl;
        return 0;
    }

    // 右端から見て A, B, C がすべて揃う最後の開始位置 R（右区間の境界上限の基準）
    a_cnt = 0;
    b_cnt = 0;
    c_cnt = 0;
    ll R = -1;
    repR(i, N) {
        if (S[i] == 'A') a_cnt++;
        else if (S[i] == 'B') b_cnt++;
        else if (S[i] == 'C') c_cnt++;
        if (a_cnt > 0 && b_cnt > 0 && c_cnt > 0) {
            R = i;
            break;
        }
    }
    if (R == -1) {
        cout << 0 << endl;
        return 0;
    }

    // L+1 から始めて A, B, C が最初に揃う位置 min_R
    a_cnt = 0;
    b_cnt = 0;
    c_cnt = 0;
    ll min_R = -1;
    rep2(i, L + 1, N) {
        if (S[i] == 'A') a_cnt++;
        else if (S[i] == 'B') b_cnt++;
        else if (S[i] == 'C') c_cnt++;
        if (a_cnt > 0 && b_cnt > 0 && c_cnt > 0) {
            min_R = i;
            break;
        }
    }
    dprint(L, R, min_R);
// 2. min_R の判定と、尺取り法の上限を R - 1（j < R）に変更
    if (min_R == -1 || min_R >= R) {
        cout << 0 << endl;
        return 0;
    }

    // 初期状態：中央区間は S[(L+1) .. min_R]
    a_cnt = 0;
    b_cnt = 0;
    c_cnt = 0;
    rep2(k, L + 1, min_R + 1) {
        if (S[k] == 'A') a_cnt++;
        else if (S[k] == 'B') b_cnt++;
        else if (S[k] == 'C') c_cnt++;
    }

    ll i = L + 1;
    ll j = min_R;
    ll ans = 0;

    while (i < R) {
        // 中央区間 [i, j] に A, B, C が揃う最小の j（上限 R - 1）まで進める
        while (j < R && !(a_cnt > 0 && b_cnt > 0 && c_cnt > 0)) {
            j++;
            if (j >= R) break;
            if (S[j] == 'A') a_cnt++;
            else if (S[j] == 'B') b_cnt++;
            else if (S[j] == 'C') c_cnt++;
        }

        if (j < R && a_cnt > 0 && b_cnt > 0 && c_cnt > 0) {
            ans += R - j;  // j から R - 1 までの個数 = (R - 1) - j + 1
        } else {
            break;
        }

        dprint(ans);
        dprint(i, j);
        dprint(a_cnt, b_cnt, c_cnt);

        // 次の i に進むため、現在の S[i] を中央区間から外す
        if (S[i] == 'A') a_cnt--;
        else if (S[i] == 'B') b_cnt--;
        else if (S[i] == 'C') c_cnt--;
        i++;
    }

    cout << ans << endl;
    return 0;
}

/*
12
 A A B C C A B C C B C A
0 1 2 3 4 5 6 7 8 9 1011
*/