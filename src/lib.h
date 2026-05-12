#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>

struct node
{
    int8_t to;
    int cost;

    node(int8_t t, int c) : to(t), cost(c) {}
};

struct DijkstraResult {
    int distance;
    std::vector<int8_t> parent;
};

class Train
{
    private:
        std::vector<std::vector<node>> graph;
        std::vector<std::string> output;
        int cost;
        int8_t A, B;
        bool calculated = false;
        bool solvable = true;

        DijkstraResult run_dijkstra(int8_t ignore_u = -1, int8_t ignore_v = -1) const noexcept;
        
        void initialize_x_edges(std::vector<std::vector<bool>>& x_map) noexcept;
        void set_all_x_costs(const std::vector<std::vector<bool>>& x_map, int new_cost) noexcept;
        bool is_problem_solvable(const std::vector<std::vector<bool>>& x_map) noexcept;
        bool find_first_x_on_path(const std::vector<int8_t>& parent, const std::vector<std::vector<bool>>& x_map, int8_t& u, int8_t& v) const noexcept;
        void update_edge_weight(int8_t u, int8_t v, int new_cost) noexcept;
        int get_edge_cost(int8_t u, int8_t v) const noexcept;
        void perform_weight_balancing(const std::vector<std::vector<bool>>& x_map) noexcept;
        void finalize_unused_edges(const std::vector<std::vector<bool>>& x_map) noexcept;

        void set_output();
        
    public:
        Train() : graph(27) {}
        void set_cost(const int &A, const int &B, const int &cost) noexcept;
        void add_path(const int8_t &node_a, const int8_t &node_b, const int &cost) noexcept; // x = 0
        void parse_input(const std::vector<std::string> &lines) noexcept; // parses the input and puts it into the graph
        void calculate() noexcept; //calculates the edges and sets them than runs set_output
        
        std::vector<std::string> get_output(); 
        std::vector<std::vector<node>> get_graph() const noexcept; 

        friend std::ostream& operator<<(std::ostream& os, const Train& train); // returns the output as os
};