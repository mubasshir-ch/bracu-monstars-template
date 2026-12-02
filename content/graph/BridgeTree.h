/**
 * Author: Shafin
 * Date: 2026-12-2
 * License: CC0
 * Source: folklore
 * Description: Finds bridges, cut points, and builds the
 * 2-edge-connected bridge tree. Nodes [1, n], edges [0, m).
 * Handles multi-edges and self-loops.
 * Call \texttt{add\_edge(u, v)} then \texttt{build()}.
 * \texttt{is\_bridge[id]}: 1 if id-th edge (0-indexed) is a bridge.
 * \texttt{is\_cut[u]}: 1 if node u is an articulation point.
 * \texttt{comp[u]}: 2-ECC ID (1..\texttt{comp\_count}) of node u.
 * \texttt{comp\_nodes[c]}, \texttt{comp\_sz[c]}: nodes and size of 2-ECC c.
 * \texttt{tree}: adjacency list of compressed bridge tree.
 * Time: O(V + E)
 * Status: Tested
 */
#pragma once

struct BridgeTree {
	int n, m = 0, timer = 0, comp_count = 0;
	vector<pii> edges; vector<vector<pii>> adj;
	vi tin, low, comp, comp_sz, is_bridge, is_cut;
	vector<vi> comp_nodes, tree;

	BridgeTree(int n) : n(n), adj(n + 1), tin(n + 1),
		low(n + 1), comp(n + 1) {}
	void add_edge(int u, int v) {
		adj[u].push_back({v, m}); adj[v].push_back({u, m});
		edges.push_back({u, v}); m++;
	}
	void dfs_bridges(int u, int p) {
		tin[u] = low[u] = ++timer; int ch = 0;
		for (auto [v, id] : adj[u]) if (id != p) {
			if (tin[v]) low[u] = min(low[u], tin[v]);
			else {
				ch++; dfs_bridges(v, id);
				low[u] = min(low[u], low[v]);
				if (low[v] > tin[u]) is_bridge[id] = 1;
				if (p != -1 && low[v] >= tin[u]) is_cut[u] = 1;
			}
		}
		if (p == -1 && ch > 1) is_cut[u] = 1;
	}
	void dfs_compress(int u, int c) {
		comp[u] = c; comp_nodes[c].push_back(u); comp_sz[c]++;
		for (auto [v, id] : adj[u])
			if (!comp[v] && !is_bridge[id]) dfs_compress(v, c);
	}
	void build() {
		is_bridge.assign(m, 0); is_cut.assign(n + 1, 0);
		rep(i, 1, n + 1) if (!tin[i]) dfs_bridges(i, -1);
		comp_nodes.assign(1, {}); comp_sz.assign(1, 0);
		rep(i, 1, n + 1) if (!comp[i]) {
			comp_nodes.emplace_back(); comp_sz.push_back(0);
			dfs_compress(i, ++comp_count);
		}
		tree.assign(comp_count + 1, {});
		rep(id, 0, m) if (is_bridge[id]) {
			int u = comp[edges[id].first];
			int v = comp[edges[id].second];
			tree[u].push_back(v); tree[v].push_back(u);
		}
	}
};
