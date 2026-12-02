/**
 * Author: Shafin
 * Date: 2026-12-02
 * License: CC0
 * Source: https://cp-algorithms.com/geometry/minkowski.html
 * Description: Minkowski sum $A + B = \{a+b \mid a \in A, b \in B\}$.
 * P and Q must be strictly convex and CCW-oriented.
 * For min distance between P and Q, compute P + (-Q) and
 * find min distance from (0, 0) to the resulting polygon.
 * Time: O(|P| + |Q|)
 * Status: Tested
 */
#pragma once

#include "Point.h"

typedef Point<ll> P;
void reorder_polygon(vector<P>& p) {
	int pos = 0;
	rep(i, 1, sz(p))
		if (tie(p[i].y, p[i].x) < tie(p[pos].y, p[pos].x))
			pos = i;
	rotate(p.begin(), p.begin() + pos, p.end());
}
int half(P p) { return p.y < 0 || (p.y == 0 && p.x < 0); }
vector<P> minkowski(vector<P> p, vector<P> q) {
	if (p.empty() || q.empty()) return {};
	if (sz(p) == 1) { for (auto& x : q) x = x+p[0]; return q; }
	if (sz(q) == 1) { for (auto& x : p) x = x+q[0]; return p; }
	reorder_polygon(p); reorder_polygon(q);
	p.push_back(p[0]); p.push_back(p[1]);
	q.push_back(q[0]); q.push_back(q[1]);
	vector<P> res;
	int i = 0, j = 0;
	while (i < sz(p) - 2 || j < sz(q) - 2) {
		res.push_back(p[i] + q[j]);
		if (i == sz(p) - 2) ++j;
		else if (j == sz(q) - 2) ++i;
		else {
			P u = p[i + 1] - p[i], v = q[j + 1] - q[j];
			int hu = half(u), hv = half(v);
			auto c = hu != hv ? (hv - hu) : u.cross(v);
			if (c >= 0) ++i;
			if (c <= 0) ++j;
		}
	}
	return res;
}
