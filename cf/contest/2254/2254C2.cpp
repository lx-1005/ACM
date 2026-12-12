/** 
 *     author:  JiuR
 *     created: 2026-12-12 00:45:13
**/
#include <bits/stdc++.h>
#include<chrono>
using namespace std;

template<class T1, class T2> istream &operator>>(istream &cin, pair<T1, T2> &a) { return cin>>a.first>>a.second; }
template<class T1> istream &operator>>(istream &cin, vector<T1> &a) { for (auto &x:a) cin>>x; return cin; }
template<class T1> istream &operator>>(istream &cin, valarray<T1> &a) { for (auto &x:a) cin>>x; return cin; }
template<class T1, class T2> ostream &operator<<(ostream &cout, const pair<T1, T2> &a) { return cout<<a.first<<' '<<a.second; }
template<class T1, class T2> ostream &operator<<(ostream &cout, const vector<pair<T1, T2>> &a) { for (auto &x:a) cout<<x<<'\n'; return cout; }
template<class T1> ostream &operator<<(ostream &cout, const vector<T1> &a) { int n=a.size(); if (!n) return cout; cout<<a[0]; for (int i=1; i<n; i++) cout<<' '<<a[i]; return cout; }
template<class T1> ostream &operator<<(ostream &cout, const valarray<T1> &a) { int n=a.size(); if (!n) return cout; cout<<a[0]; for (int i=1; i<n; i++) cout<<' '<<a[i]; return cout; }
template<class T1> ostream &operator<<(ostream &cout, const vector<valarray<T1>> &a) { int n=a.size(); if (!n) return cout; cout<<a[0]; for (int i=1; i<n; i++) cout<<'\n'<<a[i]; return cout; }
template<class T1> ostream &operator<<(ostream &cout, const vector<vector<T1>> &a) { int n=a.size(); if (!n) return cout; cout<<a[0]; for (int i=1; i<n; i++) cout<<'\n'<<a[i]; return cout; }

struct custom_hash {
    // 防止hack
    static uint64_t splitmix64(uint64_t x) {
        // http://xorshift.di.unimi.it/splitmix64.c
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    // unordered_map<uint64_t, int, custom_hash> mp;
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }

   // unordered_map<pii, int, custom_hash> mp;
    size_t operator()(const pair<int,int>& p) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        uint64_t x = ((uint64_t)p.first << 32) | p.second;
        return splitmix64(x + FIXED_RANDOM);
    }
};

using ll = long long;
using i128 = __int128;
using pii = pair<int, int>;
#define int long long
#define rep(i,a,n) for(int i = a; i<n; i++)
#define per(i,a,n) for(int i = n-1; i>= a; i--)
#define complete_unique(a) a.erase(unique(begin(a), end(a)), end(a))
#define mst(x, a) memset(x, a, sizeof(x))
#define bitcnt(x) __builtin_popcountll(x) // 返回x的二进制1的个数
#define lowbit(x) ((x) & (-(x)))          // 返回x的最低位1表示的数
#define bitcnt_tailzero(x) __builtin_ctz(x) // 返回x的二进制末尾0的数量，等价于x的最低位1是第几位
#define bitcnt_headzero(x) (__builtin_clz(x)) // 返回x的二进制开头0的数量
#define sz(x) (int)(x.size())
// ---------------------------------------------------------------------------------------------------------------------------------------------------------------
template <typename T1, typename T2> T1 quick_mod(T1 a, T2 m) { return (T1)(a % m + m) % m; } // 求a%m: 无论a是正负，保证%m的结果在[0,m-1]中 
ll lcm(ll a, ll b) { return a / gcd(a, b) * b; }     // a和b的最小公倍数
ll quick_power(ll x, ll y, ll mod) { ll res = 1, cur = x; while (y) { if (y & 1) res = res * cur % mod; cur = cur * cur % mod; y >>= 1; } return (res % mod + mod) % mod; }
inline int combination(int n, int k) { if (n == k || k == 0) { return 1; } else { return combination(n - 1, k) + combination(n - 1, k - 1); } }
ll ceilDiv(ll n, ll m) { if (n >= 0) return (n + m - 1) / m; return n / m; }
ll floorDiv(ll n, ll m) { if (n >= 0) return n / m; return (n - m + 1) / m; }
const int inf = 0x3f3f3f3f;
// const int dx[8] = {-1, 0, 1, 0, -1, 1, 1, -1}, dy[8] = {0, 1, 0, -1, 1, 1, -1, -1};
// const int dx[4] = {0, 1, 0, -1}, dy[4] = {1, 0, -1, 0};
struct Cmp {
    bool operator()(const pii& a, const pii& b) const {
        return a.second < b.second;
    }
};
//  -----------------------------------------------------------------------------------------------------------------------------------------------------------------

/*

100
001

110
011

在C1的基础上，最小操作次数等价于奇偶坐标分开算


*/

int f(string& a, string& b) {
    int n = a.size();
    vector<vector<int>> idx(2);
    for (int i = 0; i < n; i++) {
        if (a[i] == '1') idx[0].push_back(i);
        if (b[i] == '1') idx[1].push_back(i);
    }
    
    int diff = 0;
    for (int i = 0; i < idx[0].size(); i++) {
        diff += abs(idx[0][i] - idx[1][i]);
    }
    return diff;
}

void solve() {
    int n;
    cin >> n;
    string a, b;
    cin >> a >> b;
    
    string odd_a, odd_b, even_a, even_b;
    for (int i = 0; i < n; i++) {
        if (i & 1) {
            odd_a.push_back(a[i]);
            odd_b.push_back(b[i]);
        } else {
            even_a.push_back(a[i]);
            even_b.push_back(b[i]);
        }
    }
    if (count(odd_a.begin(), odd_a.end(), '1') != count(odd_b.begin(), odd_b.end(), '1') || 
            count(even_a.begin(), even_a.end(), '1') != count(even_b.begin(), even_b.end(), '1')) {
        cout << -1 << endl;
        return;
    }
    
    cout << f(odd_a, odd_b) + f(even_a, even_b) << endl;
}

int32_t main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    // cout << fixed << setprecision(10);
    auto start_time = clock();

    int T = 1;
    cin >> T;
    while (T--) {
        solve();
    }

    auto end_time = clock();
#ifdef LOCAL
    std::cerr << "Running time is: " << static_cast<double>(end_time - start_time) / CLOCKS_PER_SEC * 1000 << "ms" << "\n";  // 输出运行时间
#endif

    return 0;
}