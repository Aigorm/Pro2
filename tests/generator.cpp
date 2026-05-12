#include "generator.h"

GraphGenerator::GraphGenerator(const unsigned int seed, const int n) 
    : seed(seed), total_tests(n), current_test(0), rng(seed) 
{
}

bool GraphGenerator::HasNext() const noexcept 
{
    return current_test < total_tests;
}

TestCase GraphGenerator::GenerateNext() 
{
    // Distributions for our graph properties
    std::uniform_int_distribution<int> dist_nodes(5, 26); 
    std::uniform_int_distribution<int> dist_cost(1, 15);  
    std::uniform_int_distribution<int> dist_target(5, 40);
    
    // Probabilities
    std::uniform_real_distribution<double> prob(0.0, 1.0);
    const double EDGE_PROBABILITY = 0.35;
    const double X_PROBABILITY = 0.25;

    TestCase test;
    test.num_nodes = dist_nodes(rng);
    test.graph.resize(26);

    std::uniform_int_distribution<int> dist_node_idx(0, test.num_nodes - 1);
    int start_idx = dist_node_idx(rng);
    int end_idx = dist_node_idx(rng);
    while (start_idx == end_idx) {
        end_idx = dist_node_idx(rng);
    }
    
    test.start_node = 'A' + start_idx;
    test.end_node = 'A' + end_idx;
    test.target_cost = dist_target(rng);

    for (int8_t u = 0; u < test.num_nodes; ++u) 
    {
        for (int8_t v = u + 1; v < test.num_nodes; ++v) 
        {
            if (prob(rng) <= EDGE_PROBABILITY) 
            {
                int edge_cost = 0;
                
                if (prob(rng) > X_PROBABILITY) {
                    edge_cost = dist_cost(rng); 
                }

                test.graph[u].push_back(Edge(v, edge_cost));
                test.graph[v].push_back(Edge(u, edge_cost));
            }
        }
    }

    current_test++;
    return test;
}