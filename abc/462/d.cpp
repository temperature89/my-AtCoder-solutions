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

const ll INF = 2e18; // INF+INFがオーバフローしない程度の大きい値
void answer(bool res)
{
    if (res)
        cout << "Yes\n";
    else
        cout << "No\n";
}

template <typename T>
void printV(T A)
{
    for (auto a : A)
    {
        cout << a << " ";
    }
    cout << endl;
}

// pairの出力用 (vectorの中にpairが入っている場合などに便利)
template <typename T, typename U>
ostream &operator<<(ostream &os, const pair<T, U> &p)
{
    os << "(" << p.first << ", " << p.second << ")";
    return os;
}

// vectorの出力用
template <typename T>
ostream &operator<<(ostream &os, const vector<T> &v)
{
    os << "[";
    for (size_t i = 0; i < v.size(); i++)
    {
        os << v[i] << (i == v.size() - 1 ? "" : " ");
    }
    os << "]";
    return os;
}

template <typename... Args>
void dprint(Args... args)
{
    if (!DEBUG)
        return; // デバッグOFF時は何もしない

    if constexpr (sizeof...(args) > 0)
    {
        int i = 0;
        int size = sizeof...(args);
        // 最後の要素以外は直後に "," を出力する
        ((cout << args << (++i < size ? "," : "")), ...);
    }
    cout << endl; // 最後に改行
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll N, D;
    cin >> N >> D;
    ll LIM = 1000005; // 配列外参照を防ぐため少し余裕を持たせる
    // ll LIM = 21;  // 配列外参照を防ぐため少し余裕を持たせる
    vector<ll> time(LIM, 0);

    rep(i, N)
    {
        ll s, t;
        cin >> s >> t;
        s--;
        t--;
        if (t - s >= D)
        {
            time[s] += 1;
            time[t - D + 1] -= 1;
        }
    }
    ll sum = 0;
    rep(i, LIM)
    {
        sum += time[i];
        time[i] = sum;
    }
    dprint(time);
    ll c = 0;
    ll ans = 0;
    rep(i, LIM)
    {
        c = time[i];
        ans += c * (c - 1) / 2;
    }
    cout << ans << endl;
    // // ll LIM = 1000001;
    // ll LIM = 21;
    // vector<ll> time(LIM,0);
    // rep(i,N) {
    //     ll s,t;
    //     cin >> s >> t;
    //     s--;t--;
    //     time[s] += 1;
    //     time[t] -= 1;
    // }
    // ll sum = 0;
    // rep(i,LIM) {
    //     sum += time[i];
    //     time[i] = sum;
    // }
    // ll i = 0;
    // ll ans = 0;
    // while (i < LIM - 1) {
    //     if (time[i] >= 2) {
    //         ll n = time[i];
    //         ll dur = 0;
    //         while (time[i] == n) {
    //             i++;
    //             dur++;
    //         }
    //         if (dur >= D) {
    //             ll combi = n * (n - 1) / 2;
    //             ans += combi * (dur - D + 1);
    //         }
    //         dprint(dur);
    //     } else {
    //         i++;
    //     }
    // }
    // dprint(time);
    // // dprint(time[0]);
    // cout << ans << endl;
    return 0;
}
/*
3 1
1 4
1 4
1 4

*/