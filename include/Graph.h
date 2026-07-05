#pragma once
#include <vector>
#include <utility>

struct Edge {
    int target_node;
    double weight;
    bool is_shortcut = false;
    int left_parent_id = -1;  // Keeps your original fields
    int right_parent_id = -1; // Keeps your original fields
    bool is_backward = false;
    int edge_id = -1;        // Unique stable ID
};

class ForwardStarGraph {
private:
    std::vector<int> head;
    std::vector<Edge> edges;

public:
    ForwardStarGraph() {}

    void build_graph(int number_of_nodes, const std::vector<std::pair<int, Edge>>& raw_edges) {
        head.assign(number_of_nodes + 2, 0);
        edges.resize(raw_edges.size());

        std::vector<int> degree(number_of_nodes + 1, 0);
        for (size_t i = 0; i < raw_edges.size(); i++) {
            degree[raw_edges[i].first]++;
        }

        for (int i = 0; i <= number_of_nodes; i++) {
            head[i + 1] = head[i] + degree[i];
        }

        std::vector<int> current_pos = head;
        for (size_t i = 0; i < raw_edges.size(); i++) {
            int u = raw_edges[i].first;
            edges[current_pos[u]++] = raw_edges[i].second;
        }
    }

    void get_outgoing_edges(int node, int& start_index, int& end_index) const {
        start_index = head[node];
        end_index = head[node + 1];
    }

    const Edge& get_edge(int idx) const { return edges[idx]; }
    int get_num_nodes() const { return (head.empty()) ? 0 : (int)head.size() - 2; }
    int get_num_edges() const { return (int)edges.size(); }
};