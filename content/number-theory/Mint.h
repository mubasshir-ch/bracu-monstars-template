/**
 * Author: BRACU_Monstars
 * Date: 2026-11-30
 * Description: Modular arithmetic struct for prime MOD.
 */
#pragma once

const int MOD = 998244353;
struct Mint {
	int val;
	Mint(ll v = 0) { val = (v % MOD + MOD) % MOD; }
	Mint operator+(const Mint& o) const { return Mint(val + o.val); }
	Mint operator-(const Mint& o) const { return Mint(val - o.val); }
	Mint operator*(const Mint& o) const { return Mint(1LL * val * o.val); }
	Mint operator/(const Mint& o) const { return *this * o.inv(); }
	Mint& operator+=(const Mint& o) { val = (val + o.val) % MOD; return *this; }
	Mint& operator-=(const Mint& o) { val = (val - o.val + MOD) % MOD; return *this; }
	Mint& operator*=(const Mint& o) { val = (1LL * val * o.val) % MOD; return *this; }
	Mint& operator/=(const Mint& o) { *this *= o.inv(); return *this; }
	Mint operator-() const { return Mint(val == 0 ? 0 : MOD - val); }
	Mint pow(ll p, Mint ans = 1) const {
		for (Mint b = *this; p > 0; p >>= 1, b *= b)
			if (p & 1) ans *= b;
		return ans;
	}
	Mint inv() const { return pow(MOD - 2); }
	bool operator==(const Mint& o) const { return val == o.val; }
	bool operator!=(const Mint& o) const { return val != o.val; }
	Mint& operator++() { val = (val + 1) % MOD; return *this; }
	Mint operator++(signed) { Mint t = *this; ++(*this); return t; }
	Mint& operator--() { val = (val - 1 + MOD) % MOD; return *this; }
	Mint operator--(signed) { Mint t = *this; --(*this); return t; }
	friend ostream& operator<<(ostream& os, const Mint& m) { return os << m.val; }
	friend istream& operator>>(istream& is, Mint& m) {
		ll v; is >> v; m = Mint(v); return is;
	}
};
