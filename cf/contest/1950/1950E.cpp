#include <bits/stdc++.h>
using namespace std;

int diff(string& a, string& b) {
    int cnt = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        cnt += a[i] != b[i];
    }
    return cnt;
}

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;
    for(int i = 1; i <= n; i++) {
        if (n % i) continue; 

        string s1, s2;
        for (int j = 0; j < n / i; j++) {
            s1 += s.substr(0, i);
            s2 += s.substr(n - i);
        }
        if (diff(s1, s) < 2 || diff(s2, s) < 2) {
            cout << i << endl;
            return;
        }
    }
    cout << n << endl;
}

int32_t main(){
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
}