#pragma once
#include <vector>
#include <queue>
#include <utility>
#include "Graph.h"

class NodeOrdering {
private:
    const double INF = 1e18;

    double local_witness_search(int s, int t, int x, const ForwardStarGraph& g, const std::vector<bool>& c, double lim) {
        std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, std::greater<std::pair<double, int>>> pq;
        std::vector<double> d(g.get_num_nodes() + 1, INF);
        d[s] = 0.0;
        pq.emplace(0.0, s);

        while (!pq.empty()) {
            auto [dist, u] = pq.top();
            pq.pop();

            if (dist > d[u]) continue;
            if (dist > lim) break;
            if (u == t) return d[t];

            int s_idx, e_idx;
            g.get_outgoing_edges(u, s_idx, e_idx);
            for (int i = s_idx; i < e_idx; i++) {
                const Edge& e = g.get_edge(i);
                int v = e.target_node;
                if (v == x || c[v] || e.is_backward) continue;

                if (d[u] + e.weight < d[v]) {
                    d[v] = d[u] + e.weight;
                    pq.emplace(d[v], v);
                }
            }
        }
        return d[t];
    }

public:
    int get_edge_difference(int node, const ForwardStarGraph& g, const std::vector<bool>& c, std::vector<Edge>& sc) {
        int in_deg = 0, out_deg = 0, s_idx, e_idx;
        g.get_outgoing_edges(node, s_idx, e_idx);

        std::vector<Edge> out_edges;
        for (int i = s_idx; i < e_idx; i++) {
            if (!g.get_edge(i).is_backward) {
                out_edges.push_back(g.get_edge(i));
                if (!c[g.get_edge(i).target_node]) out_deg++;
            }
        }

        std::vector<std::pair<int, Edge>> in_edges;
        for (int u = 0; u <= g.get_num_nodes(); u++) {
            if (c[u] || u == node) continue;
            int start, end;
            g.get_outgoing_edges(u, start, end);
            for (int i = start; i < end; i++) {
                const Edge& e = g.get_edge(i);
                if (!e.is_backward && e.target_node == node) {
                    in_edges.push_back({u, e});
                    in_deg++;
                }
            }
        }

        for (const auto& in_e : in_edges) {
            int p = in_e.first;
            const Edge& e1 = in_e.second;

            for (const auto& e2 : out_edges) {
                int q = e2.target_node;
                if (p == q || c[q]) continue;

                double path_w = e1.weight + e2.weight;
                double wit_w = local_witness_search(p, q, node, g, c, path_w);

                if (wit_w > path_w) {
                    Edge s_edge;
                    s_edge.target_node = q;
                    s_edge.weight = path_w;
                    s_edge.is_shortcut = true;
                    s_edge.left_parent_id = e1.edge_id;  // Uses stable IDs
                    s_edge.right_parent_id = e2.edge_id; // Uses stable IDs
                    sc.push_back(s_edge);
                }
            }
        }
        return (int)sc.size() - (in_deg + out_deg);
    }
};