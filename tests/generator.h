#pragma once
#include <vector>
#include <random>
#include <cstdint>

struct Edge {
    int8_t to;
    int cost;

    Edge(int8_t t, int c) : to(t), cost(c) {}
};

struct TestCase {
    int num_nodes; 
    std::vector<std::vector<Edge>> graph;
    char start_node;
    char end_node;
    int target_cost;
};

class GraphGenerator
{
private:
    const unsigned int seed;
    const int total_tests;
    int current_test;

    std::mt19937 rng; 

public:
    GraphGenerator(const unsigned int seed, const int n);

    bool HasNext() const noexcept;

    TestCase GenerateNext();
};