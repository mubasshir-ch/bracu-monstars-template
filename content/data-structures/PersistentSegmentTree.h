/**
 * Author: BRACU_Monstars
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore
 * Description: 1-indexed persistent segment tree supporting point assign and range sum queries across versions.
 * Usage:
 *  build(n); // uses a[1..n], root is tree[1]
 *  tree[v] = new Node; upd(tree[u], tree[v], 1, sz, i, x);
 *  query(tree[v], 1, sz, l, r);
 * Time: O(\log N) per update/query, O(N) build
 * Memory: O(N + Q \log N)
 * Status: Stress-tested
 */
#pragma once

struct Node {
	Node* lc = nullptr, * rc = nullptr;
	ll sum = 0;
};

const int N = 2e5 + 5;
int sz, a[N];
Node* tree[N];

void pull(Node* u) {
	u->sum = u->lc->sum + u->rc->sum;
}
void build(Node* u, int l, int r) {
	if (l == r) { u->sum = a[l]; return; }
	int mid = l + (r - l) / 2;
	build(u->lc = new Node, l, mid);
	build(u->rc = new Node, mid + 1, r);
	pull(u);
}
void build(int n) {
	sz = n; build(tree[1] = new Node, 1, sz);
}
void upd(Node* u, Node* v, int l, int r, int i, int x) {
	if (l == r) { v->sum = x; return; }
	v->lc = u->lc, v->rc = u->rc;
	int mid = l + (r - l) / 2;
	if (i <= mid) upd(u->lc, v->lc = new Node, l, mid, i, x);
	else upd(u->rc, v->rc = new Node, mid + 1, r, i, x);
	pull(v);
}
ll query(Node* u, int l, int r, int ql, int qr) {
	if (l > qr || r < ql) return 0;
	if (l >= ql && r <= qr) return u->sum;
	int mid = l + (r - l) / 2;
	return query(u->lc, l, mid, ql, qr) + query(u->rc, mid + 1, r, ql, qr);
}
