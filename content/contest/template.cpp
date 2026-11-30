/**
 * Author: Mubasshir Chowdhury
 * Date: 2026-11-30
 * Description:
 */
// BRACU_Monstars
// #pragma gcc optimize("o3,unroll-loops")
// #pragma gcc target("avx2,bmi,bmi2,lzcnt,popcnt")
// #include "bits/extc++.h"
#include "bits/stdc++.h" /** keep-include */

#ifndef debug
#define debug(...)
#endif

// using namespace __gnu_pbds;
using namespace std;
#define int long long
#define ll long long
#define pii pair<int, int>
#define vi vector<int>
#define vp vector<pii>
#define vvi vector<vi>
#define a3 array<int, 3>
#define a4 array<int, 4>
#define sz(v) (int)(v).size()
#define sza(_x) ((int)(_x).size())
#define all(v) begin(v), end(v)
#define rep(i, a, b) for (int i = a; i < (b); ++i)
#define REPF(_i, _a, _b) for (int _i = _a; _i <= _b; _i++)
#define REPB(_i, _a, _b) for (int _i = _a; _i >= _b; _i--)
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
#define uid(l, r) uniform_int_distribution<ll>(l, r)(rng)
template <class t> using V = vector<t>;
template <typename T1, typename T2> using P = pair<T1, T2>;
template <typename t> bool chmin(t &a, t b) { return b < a ? a = b, true : false; }
template <typename t> bool chmax(t &a, t b) { return b > a ? a = b, true : false; }
template <typename T> void printAll(T& a, string sep = " ", string fin = "\n") {
	for (auto& ele : a) cout << ele << sep;
	cout << fin;
}
template <typename... Args> void out(Args... args) {
	((cout << args << " "), ...);
}
template <typename T> void makeUnique(T& a) {
	a.erase(unique(all(a)), a.end());
}

void testCase() {}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	cout.tie(0);
	cout << fixed << setprecision(15);

	int T = 1;
	cin >> T;
	for (int ti = 1; ti <= T; ++ti) {
		testCase();
	}
}
