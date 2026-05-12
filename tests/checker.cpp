#include "checker.h"
#include <queue>
#include <climits>
#include <iostream>

bool Checker::VerifySolution(const std::vector<std::vector<node>>& final_graph, 
                             int8_t A, int8_t B, int target_cost) noexcept
{
    for (size_t u = 0; u < final_graph.size(); ++u) {
        for (const auto& edge : final_graph[u]) {
            if (edge.cost <= 0) {
                std::cerr << "[CHECKER FAILED] Invalid edge cost detected: " << edge.cost 
                          << " from node " << u << " to " << (int)edge.to << ".\n";
                return false;
            }
        }
    }

    std::vector<int> dist(final_graph.size(), INT32_MAX);
    std::priority_queue<std::pair<int, int8_t>, 
                        std::vector<std::pair<int, int8_t>>, 
                        std::greater<std::pair<int, int8_t>>> pq;

    dist[A] = 0;
    pq.push({0, A});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) continue;

        for (const auto& edge : final_graph[u]) {
            int w = edge.cost;
            int8_t v = edge.to;

            if (w == INT32_MAX) continue; 

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[B] != target_cost) {
        std::cerr << "[CHECKER FAILED] Shortest path is " << dist[B] 
                  << ", but target cost was " << target_cost << ".\n";
        return false;
    }

    return true;
}