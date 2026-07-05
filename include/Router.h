#pragma once
#include <vector> 
#include <queue>
#include <algorithm>
#include "Graph.h"

using pdi = std::pair<double, int>;

class Router {
private:
    const double INF = 1e18;

    // Recursively unpacks a path between two nodes u and v using shortcut pointers
    void unpack_nodes(int u, int v, const std::vector<Edge>& edge_pool, const ForwardStarGraph& graph, std::vector<int>& physical_path) {
        // Find if there is an active shortcut or edge between u and v
        int match_edge_id = -1;
        
        // Check outgoing edges from u in the graph to find the active edge ID
        int start, end;
        graph.get_outgoing_edges(u, start, end);
        for (int i = start; i < end; i++) {
            const Edge& e = graph.get_edge(i);
            if (e.target_node == v && !e.is_backward) {
                match_edge_id = e.edge_id;
                break;
            }
        }

        // If not found as a forward edge, check backward edges from v to u
        if (match_edge_id == -1) {
            graph.get_outgoing_edges(v, start, end);
            for (int i = start; i < end; i++) {
                const Edge& e = graph.get_edge(i);
                if (e.target_node == u && e.is_backward) {
                    match_edge_id = e.edge_id;
                    break;
                }
            }
        }

        if (match_edge_id != -1 && edge_pool[match_edge_id].is_shortcut) {
            const Edge& shortcut = edge_pool[match_edge_id];
            
            // In a CH shortcut u -> v bypassing x:
            // left_parent is u -> x, right_parent is x -> v
            int left_target = edge_pool[shortcut.left_parent_id].target_node;
            int right_target = edge_pool[shortcut.right_parent_id].target_node;
            
            // The intermediate contracted node 'x' is the target of the left parent
            int x = left_target; 

            // Recursively resolve the left half (u -> x) and right half (x -> v)
            unpack_nodes(u, x, edge_pool, graph, physical_path);
            unpack_nodes(x, v, edge_pool, graph, physical_path);
        } else {
            // Base physical edge reached
            physical_path.push_back(v);
        }
    }

public:
    Router() {}

    std::pair<double, std::vector<int>> get_shortest_path(int s, int t, const ForwardStarGraph& graph, int number_of_nodes, const std::vector<int>& rank, const std::vector<Edge>& edge_pool) {
        if (s == t) return {0.0, {s}};

        std::vector<double> dist_f(number_of_nodes + 1, INF);
        std::vector<double> dist_b(number_of_nodes + 1, INF);
        std::vector<bool> vis_f(number_of_nodes + 1, false);
        std::vector<bool> vis_b(number_of_nodes + 1, false);

        std::vector<int> parent_node_f(number_of_nodes + 1, -1);
        std::vector<int> parent_node_b(number_of_nodes + 1, -1);

        std::priority_queue<pdi, std::vector<pdi>, std::greater<pdi>> pq_f, pq_b;

        dist_f[s] = 0.0;
        dist_b[t] = 0.0;
        pq_f.emplace(0.0, s);
        pq_b.emplace(0.0, t);

        double mu = INF;
        int meeting_node = -1;

        while (!pq_f.empty() || !pq_b.empty()) {
            if (!pq_f.empty() && !pq_b.empty() && pq_f.top().first + pq_b.top().first >= mu) break;

            if (!pq_f.empty()) {
                auto [d, node] = pq_f.top();
                pq_f.pop();
                if (!vis_f[node]) {
                    vis_f[node] = true;
                    if (vis_b[node] && dist_f[node] + dist_b[node] < mu) {
                        mu = dist_f[node] + dist_b[node];
                        meeting_node = node;
                    }
                    int start, end;
                    graph.get_outgoing_edges(node, start, end);
                    for (int i = start; i < end; i++) {
                        const Edge& e = graph.get_edge(i);
                        if (e.is_backward) continue; 
                        int v = e.target_node;
                        double new_d = d + e.weight;
                        if (rank[node] < rank[v] && dist_f[v] > new_d) {
                            dist_f[v] = new_d;
                            parent_node_f[v] = node;
                            pq_f.emplace(new_d, v);
                            if (vis_b[v] && dist_f[v] + dist_b[v] < mu) {
                                mu = dist_f[v] + dist_b[v];
                                meeting_node = v;
                            }
                        }
                    }
                }
            }

            if (!pq_b.empty()) {
                auto [d, node] = pq_b.top();
                pq_b.pop();
                if (!vis_b[node]) {
                    vis_b[node] = true;
                    if (vis_f[node] && dist_f[node] + dist_b[node] < mu) {
                        mu = dist_f[node] + dist_b[node];
                        meeting_node = node;
                    }
                    int start, end;
                    graph.get_outgoing_edges(node, start, end);
                    for (int i = start; i < end; i++) {
                        const Edge& e = graph.get_edge(i);
                        if (!e.is_backward) continue;
                        int v = e.target_node;
                        double new_d = d + e.weight;
                        if (rank[node] < rank[v] && dist_b[v] > new_d) {
                            dist_b[v] = new_d;
                            parent_node_b[v] = node;
                            pq_b.emplace(new_d, v);
                            if (vis_f[v] && dist_f[v] + dist_b[v] < mu) {
                                mu = dist_f[v] + dist_b[v];
                                meeting_node = v;
                            }
                        }
                    }
                }
            }
        }

        if (mu == INF) return { -1.0, {} };

        // 1. Generate the Top-Level Milestone Skeleton Nodes
        std::vector<int> forward_skeleton;
        int curr = meeting_node;
        while (curr != s) {
            forward_skeleton.push_back(curr);
            curr = parent_node_f[curr];
        }
        std::reverse(forward_skeleton.begin(), forward_skeleton.end());

        std::vector<int> backward_skeleton;
        curr = meeting_node;
        while (curr != t) {
            backward_skeleton.push_back(parent_node_b[curr]);
            curr = parent_node_b[curr];
        }

        std::vector<int> full_skeleton = {s};
        for (int node : forward_skeleton) full_skeleton.push_back(node);
        for (int node : backward_skeleton) full_skeleton.push_back(node);

        // 2. Unpack transitions based on adjacent skeleton nodes
        std::vector<int> final_path = {s};
        for (size_t i = 0; i < full_skeleton.size() - 1; i++) {
            unpack_nodes(full_skeleton[i], full_skeleton[i + 1], edge_pool, graph, final_path);
        }

        return { mu, final_path };
    }
};