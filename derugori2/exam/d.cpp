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

ll N;
vector<ll> H(N), S(N);
vector<ll> limit(N);
// 最大値をx以下にすることは可能か？
// H[i] + S[i] * min_sec <= x となる最小のmin_secを求める
// heapq?
bool check(ll x) {
    rep(i,N) {
        if(H[i] > x) return false;
        ll min_sec = (x - H[i]) / S[i];
        limit[i] = min_sec;
    }
    dprint(limit);
    sort(all(limit));
    rep(i,N) {
        if(limit[i] < i) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N;
    H.assign(N,0);
    S.assign(N,0);
    limit.assign(N,0);
    INP2(H,S);
    ll left = 0;
    ll right = INF;
    ll mid = 0;
    while (right - left > 1) {
        mid = (right + left) / 2;
        dprint(left, right,mid);
        if (check(mid) == true) {
            right = mid;
            dprint("true");
        } else {
            left = mid;
            dprint("false");
        }
    }
    cout << right << endl;;
    // ll ans = -1;
    // vector<ll> HH(N,-1);
    // rep(i,N) {
    //     rep(k,N){
    //         if(H[k] != -1) HH[k] = H[k] + S[k] * i;
    //         else HH[k] = -1;
    //     }
    //     dprint(HH);
    //     ll max_i = -1;
    //     ll max_h = -1;
    //     rep(j,N) {
    //         if(HH[j] == -1) continue;
    //         if(HH[j] > max_h) {
    //             max_h = HH[j];
    //             max_i = j;
    //         } else if (HH[j] == max_h) {
    //             if(S[j] > S[max_i]) {
    //                 max_i = j;
    //             }
    //         }
    //     }
    //     H[max_i] = -1;
    //     dprint(max_h);
    //     ans = max(ans, max_h);
    // }
    // cout << ans << endl;
    return 0;
}

/*
21 2
14 7
12 4
5  6

21
21
20
23
*/