/**
 * Author: BRACU_Monstars
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore
 * Description: Sorts points counterclockwise around \texttt{o} by polar angle in $(-\pi, \pi]$ (matching \texttt{atan2}, origin first, ties broken by distance).
 * Time: O(N \log N)
 * Status: Tested
 */
#pragma once

#include "Point.h"

typedef Point<ll> P;
int quad(P p) {
	if (p.x == 0 && p.y == 0) return -1;
	if (p.x < 0 && p.y < 0) return 0;
	if (p.x >= 0 && p.y < 0) return 1;
	if (p.x >= 0 && p.y >= 0) return 2;
	return 3;
}
void polarSort(vector<P>& pts, P o = P(0, 0)) {
	sort(all(pts), [&](P a, P b) {
		a = a - o; b = b - o;
		int qa = quad(a), qb = quad(b);
		if (qa != qb) return qa < qb;
		ll c = a.cross(b);
		return c != 0 ? c > 0 : a.dist2() < b.dist2();
	});
}
