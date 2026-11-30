/**
 * Author: BRACU_Monstars
 * Date: 2026-11-30
 * Description: DSU on tree (Sack) for offline subtree queries.
 * Time: O(N \log N)
 */
#pragma once

int timer = 0;
vi sub, tin, tout, node_at, heavy;
vector<vi> G;
void add(int u); void del(int u); void getAns(int u);

void dfs_sz(int u = 1, int p = 1) {
	sub[u] = 1; tin[u] = ++timer; node_at[timer] = u; heavy[u] = 0;
	int max_sz = 0;
	for (auto& v : G[u]) if (v != p) {
		dfs_sz(v, u); sub[u] += sub[v];
		if (sub[v] > max_sz) max_sz = sub[v], heavy[u] = v;
	}
	tout[u] = timer;
}
void dfs_sack(int u = 1, int p = 1, bool keep = false) {
	for (auto& v : G[u])
		if (v != p && v != heavy[u]) dfs_sack(v, u, false);
	if (heavy[u]) dfs_sack(heavy[u], u, true);
	for (auto& v : G[u]) if (v != p && v != heavy[u])
		for (int t = tin[v]; t <= tout[v]; t++) add(node_at[t]);
	add(u); getAns(u);
	if (!keep)
		for (int t = tin[u]; t <= tout[u]; t++) del(node_at[t]);
}
