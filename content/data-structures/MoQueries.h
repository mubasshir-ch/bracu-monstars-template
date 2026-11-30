/**
 * Author: BRACU_Monstars
 * Date: 2026-11-30
 * Description: Mo's algorithm for offline range queries $[l, r]$.
 * Time: O((N + Q) \sqrt N)
 */
#pragma once

const int SZ = 350; // ~N/sqrt(Q)
struct Query {
	int l, r, id;
	bool operator<(const Query& o) const {
		int b1 = l / SZ, b2 = o.l / SZ;
		if (b1 != b2) return b1 < b2;
		return (b1 & 1) ? (r < o.r) : (r > o.r);
	}
};

void add(int i); void del(int i); void getAns(int id);
void mo(vector<Query>& queries) {
	sort(all(queries));
	int curr_l = 0, curr_r = -1;
	for (auto& q : queries) {
		while (curr_l > q.l) add(--curr_l);
		while (curr_r < q.r) add(++curr_r);
		while (curr_l < q.l) del(curr_l++);
		while (curr_r > q.r) del(curr_r--);
		getAns(q.id);
	}
}
