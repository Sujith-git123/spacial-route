// #include <iostream>
// #include <vector>
// #include "Points.h"
// #include "Quadtree.h"

// int main() {
//     BoundingBox cityBoundary{0.0, 0.0, 100.0, 100.0};
//     QuadNode centralRegistry(cityBoundary);

//     // 1. Register Car A (ID: 101) at its starting location in the bottom-left
//     Points carA_old{10.5, 15.2, 101};
//     centralRegistry.insert(carA_old);
    
//     // Insert another static car nearby
//     centralRegistry.insert(Points{12.0, 14.0, 104}); 

//     std::cout << "🚀 Initialized vehicles on the map.\n";

//     // 2. Query the bottom-left 20x20 area
//     BoundingBox searchRange{0.0, 0.0, 20.0, 20.0};
//     std::vector<Points> nearbyVehicles;
//     centralRegistry.query_range(searchRange, nearbyVehicles);
//     std::cout << "Initial check [(0,0) to (20,20)] matches: " << nearbyVehicles.size() << " cars.\n";

//     // 3. Simulate Car A moving completely across the city to the top-right quadrant!
//     Points carA_new{85.0, 90.0, 101}; 
//     bool updateSuccess = centralRegistry.update(carA_old, carA_new);
    
//     if (updateSuccess) {
//         std::cout << "\n🔄 Car 101 successfully updated its GPS ping to (85.0, 90.0)!\n";
//     }

//     // 4. Verify Car A is no longer in the bottom-left search box
//     nearbyVehicles.clear();
//     centralRegistry.query_range(searchRange, nearbyVehicles);
//     std::cout << "\n🔍 Re-checking bottom-left range window...\n";
//     std::cout << "Cars remaining in bottom-left: " << nearbyVehicles.size() << " (Expected: 1 -> Car 104)\n";

//     // 5. Verify Car A now shows up in a top-right search box
//     BoundingBox topRightRange{80.0, 80.0, 100.0, 100.0};
//     nearbyVehicles.clear();
//     centralRegistry.query_range(topRightRange, nearbyVehicles);
//     std::cout << "\n🔍 Checking top-right range window [(80,80) to (100,100)]...\n";
//     std::cout << "Cars found in top-right: " << nearbyVehicles.size() << " (Vehicle ID: " << nearbyVehicles[0].id << ")\n";

//     return 0;
// }









// #include <iostream>
// #include <vector>
// #include <utility>
// #include "Graph.h"

// int main() {
//     // Define a tiny mock graph network:
//     // Node 0 -> Node 1 (weight 4.5), Node 0 -> Node 2 (weight 2.1)
//     // Node 1 -> Node 2 (weight 1.5)
//     // Node 2 -> Node 0 (weight 3.0)
//     int num_nodes = 3;
//     std::vector<std::pair<int, Edge>> raw_edges = {
//         {1, {2, 1.5}}, // Out of order input to test sorting
//         {0, {1, 4.5}},
//         {2, {0, 3.0}},
//         {0, {2, 2.1}}
//     };

//     ForwardStarGraph graph;
//     graph.build_graph(num_nodes, raw_edges);

//     std::cout << "--- Forward-Star Graph Verification ---\n";
    
//     // Verify each node's adjacent neighbors out of memory
//     for (int i = 0; i < num_nodes; i++) {
//         int start_idx, end_idx;
//         graph.get_outgoing_edges(i, start_idx, end_idx);
        
//         std::cout << "Node " << i << " edges start at idx " << start_idx 
//                   << " and end before idx " << end_idx << ":\n";
                  
//         for (int idx = start_idx; idx < end_idx; idx++) {
//             const Edge& e = graph.get_edge(idx);
//             std::cout << "  -> Target: " << e.target_node 
//                       << " | Weight: " << e.weight << "\n";
//         }
//     }
//     return 0;
// }





// #include <iostream>
// #include <vector>
// #include <utility>
// #include "Graph.h"
// #include "Router.h"

// int main() {
//     int num_nodes = 5;

//     std::vector<std::pair<int, Edge>> raw_edges = {
//         {0, {1, 4.0}},
//         {0, {2, 2.0}},
//         {1, {4, 6.0}},
//         {2, {3, 1.0}},
//         {3, {4, 3.0}},
//         // Reverse links
//         {1, {0, 4.0}},
//         {2, {0, 2.0}},
//         {4, {1, 6.0}},
//         {3, {2, 1.0}},
//         {4, {3, 3.0}}
//     };

//     ForwardStarGraph graph;
//     graph.build_graph(num_nodes, raw_edges);

//     std::cout << "=== FORWARD STAR GRAPH MEMORY DUMP ===\n";
//     for (int i = 0; i <= num_nodes; i++) {
//         int start, end;
//         graph.get_outgoing_edges(i, start, end);
//         std::cout << "Node " << i << ": memory slots [" << start << ", " << end << ")\n";
//         for (int j = start; j < end; j++) {
//             const Edge& e = graph.get_edge(j);
//             std::cout << "  -> Target Node: " << e.target_node << " (Weight: " << e.weight << ")\n";
//         }
//     }
//     std::cout << "======================================\n\n";

//     Router router;
//     double shortest_path = router.get_shortest_path(0, 4, graph, num_nodes);

//     std::cout << "-------------------------------------------\n";
//     if (shortest_path == -1.0) {
//         std::cout << "❌ Query Failed: Target node is unreachable.\n";
//     } else {
//         std::cout << "🎯 Shortest Path Cost Found: " << shortest_path << "\n";
//     }
//     std::cout << "-------------------------------------------\n";

//     return 0;
// }



// #include <iostream>
// #include <vector>
// #include <queue>
// #include <utility>
// #include "Graph.h"
// #include "NodeOrdering.h"
// #include "Router.h"

// struct NodePQElement {
//     int node_id;
//     int edge_difference;
//     bool operator>(const NodePQElement& other) const { return edge_difference > other.edge_difference; }
// };

// int main() {
//     // 5 Nodes, containing a mix of local residential streets and a faster highway bypass loop
//     int num_nodes = 5;
//     std::vector<std::pair<int, Edge>> raw_edges = {
//         {0, {1, 4.0, false, -1, -1}}, {0, {2, 2.0, false, -1, -1}},
//         {1, {4, 6.0, false, -1, -1}}, {2, {3, 1.0, false, -1, -1}},
//         {3, {4, 3.0, false, -1, -1}}, {1, {0, 4.0, false, -1, -1}},
//         {2, {0, 2.0, false, -1, -1}}, {4, {1, 6.0, false, -1, -1}},
//         {3, {2, 1.0, false, -1, -1}}, {4, {3, 3.0, false, -1, -1}}
//     };

//     ForwardStarGraph graph;
//     graph.build_graph(num_nodes, raw_edges);

//     std::vector<int> node_rank(num_nodes, -1);
//     std::vector<bool> contracted(num_nodes, false);
//     NodeOrdering order_engine;
//     std::priority_queue<NodePQElement, std::vector<NodePQElement>, std::greater<NodePQElement>> pq;

//     // Phase 1: Initialize baseline edge differences
//     for (int i = 0; i < num_nodes; i++) {
//         std::vector<Edge> temp_shortcuts;
//         int diff = order_engine.get_edge_difference(i, graph, raw_edges, contracted, temp_shortcuts);
//         pq.push({i, diff});
//     }

//     std::cout << "=== PHASE 1: PREPROCESSING GRAPH CONTRACTION ===\n";
//     int rank_step = 0;

//     // Phase 2: Dynamic contraction processing loop
//     while (!pq.empty()) {
//         NodePQElement top = pq.top();
//         pq.pop();
//         int u = top.node_id;
        
//         if (contracted[u]) continue;

//         std::vector<Edge> current_shortcuts;
//         int updated_diff = order_engine.get_edge_difference(u, graph, raw_edges, contracted, current_shortcuts);

//         if (!pq.empty() && updated_diff > pq.top().edge_difference) {
//             pq.push({u, updated_diff});
//             continue;
//         }

//         contracted[u] = true;
//         node_rank[u] = rank_step++;
//         std::cout << "Contracted Node " << u << " [Rank " << node_rank[u] << "] (Added " << current_shortcuts.size() << " shortcuts)\n";

//         bool new_shortcuts_added = false;
//         for (auto& shortcut : current_shortcuts) {
//             // Include backward search configuration rules if necessary for explicit tracking
//             shortcut.is_backward = false; 
//             raw_edges.push_back({u, shortcut});
            
//             // To allow backward query scans to see it in reverse direction from target:
//             Edge b_shortcut = shortcut;
//             b_shortcut.target_node = u; 
//             b_shortcut.is_backward = true;
//             raw_edges.push_back({shortcut.target_node, b_shortcut});

//             new_shortcuts_added = true;
//         }
//         if (new_shortcuts_added) {
//             graph.build_graph(num_nodes, raw_edges);
//         }
//     }

//     std::cout << "\n=== PHASE 2: RUNNING OPTIMIZED ROUTER QUERY ===\n";
//     Router router;
//     int source_node = 0;
//     int target_node = 4;

//     auto [shortest_distance, path] = router.get_shortest_path(source_node, target_node, graph, num_nodes, node_rank);

//     std::cout << "Query from Node " << source_node << " to Node " << target_node << "\n";
//     std::cout << "Calculated Shortest Distance: " << shortest_distance << "\n";
    
//     std::cout << "Unpacked Physical Path: ";
//     for (size_t i = 0; i < path.size(); i++) {
//         std::cout << path[i] << (i + 1 == path.size() ? "" : " -> ");
//     }
//     std::cout << "\n\n=== INTEGRATION TEST COMPLETE ===\n";

//     return 0;
// }

#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include "Graph.h"
#include "NodeOrdering.h"
#include "Router.h"

struct NodePQElement {
    int node_id;
    int edge_difference;
    bool operator>(const NodePQElement& other) const { return edge_difference > other.edge_difference; }
};

int main() {
    int num_nodes = 5;
    
    // The core raw input definition pool
    // FIX: Correct type nesting to support {source, {target, weight}}
std::vector<std::pair<int, std::pair<int, double>>> input_edges = {
    {0, {1, 4.0}}, {0, {2, 2.0}}, {1, {4, 6.0}}, {2, {3, 1.0}},
    {3, {4, 3.0}}, {1, {0, 4.0}}, {2, {0, 2.0}}, {4, {1, 6.0}},
    {3, {2, 1.0}}, {4, {3, 3.0}}
};

    std::vector<std::pair<int, Edge>> raw_edges;
    std::vector<Edge> edge_pool; // Central stable indexing array
    int global_id_counter = 0;

    for (const auto& ie : input_edges) {
        int u = ie.first;
        int v = ie.second.first;
        double w = ie.second.second;

        // Forward variant
        Edge f_edge; f_edge.target_node = v; f_edge.weight = w; f_edge.is_backward = false; f_edge.edge_id = global_id_counter++;
        raw_edges.push_back({u, f_edge});
        edge_pool.push_back(f_edge);

        // Backward variant
        Edge b_edge; b_edge.target_node = u; b_edge.weight = w; b_edge.is_backward = true; b_edge.edge_id = global_id_counter++;
        raw_edges.push_back({v, b_edge});
        edge_pool.push_back(b_edge);
    }

    ForwardStarGraph graph;
    graph.build_graph(num_nodes, raw_edges);

    std::vector<int> node_rank(num_nodes, -1);
    std::vector<bool> contracted(num_nodes, false);
    NodeOrdering order_engine;
    std::priority_queue<NodePQElement, std::vector<NodePQElement>, std::greater<NodePQElement>> pq;

    for (int i = 0; i < num_nodes; i++) {
        std::vector<Edge> temp_shortcuts;
        int diff = order_engine.get_edge_difference(i, graph, contracted, temp_shortcuts);
        pq.push({i, diff});
    }

    std::cout << "=== PHASE 1: PREPROCESSING GRAPH CONTRACTION ===\n";
    int rank_step = 0;

    while (!pq.empty()) {
        NodePQElement top = pq.top();
        pq.pop();
        int u = top.node_id;

        if (contracted[u]) continue;

        // LAZY UPDATE: Recompute edge difference only when evaluated at top of queue
        std::vector<Edge> current_shortcuts;
        int updated_diff = order_engine.get_edge_difference(u, graph, contracted, current_shortcuts);

        // If score drops from optimal state, update and defer execution
        if (!pq.empty() && updated_diff > pq.top().edge_difference) {
            pq.push({u, updated_diff});
            continue;
        }

        // Lock ranking priorities
        contracted[u] = true;
        node_rank[u] = rank_step++;
        std::cout << "Contracted Node " << u << " [Rank " << node_rank[u] << "] (Added " << current_shortcuts.size() << " shortcuts)\n";

        bool new_shortcuts_added = false;
        for (auto& shortcut : current_shortcuts) {
            int from = -1;
            for (const auto& re : raw_edges) {
                if (re.second.edge_id == shortcut.left_parent_id && !re.second.is_backward) {
                    from = re.first;
                    break;
                }
            }
            int to = shortcut.target_node;

            shortcut.edge_id = global_id_counter++;
            shortcut.is_backward = false;
            raw_edges.push_back({from, shortcut});
            edge_pool.push_back(shortcut);

            Edge b_shortcut = shortcut;
            b_shortcut.target_node = from;
            b_shortcut.is_backward = true;
            b_shortcut.edge_id = global_id_counter++;
            raw_edges.push_back({to, b_shortcut});
            edge_pool.push_back(b_shortcut);

            new_shortcuts_added = true;
        }
        if (new_shortcuts_added) {
            graph.build_graph(num_nodes, raw_edges);
        }
    }

    std::cout << "\n=== PHASE 2: RUNNING OPTIMIZED ROUTER QUERY ===\n";
    Router router;
    auto [shortest_distance, path] = router.get_shortest_path(0, 4, graph, num_nodes, node_rank, edge_pool);

    std::cout << "Shortest Distance: " << shortest_distance << "\nPath: ";
    for (size_t i = 0; i < path.size(); i++) {
        std::cout << path[i] << (i + 1 == path.size() ? "" : " -> ");
    }
    std::cout << "\n";

    return 0;
}