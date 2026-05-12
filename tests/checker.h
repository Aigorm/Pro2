#pragma once
#include <vector>
#include <cstdint>

#include "lib.h" 

class Checker
{
public:
    static bool VerifySolution(const std::vector<std::vector<node>>& final_graph, 
                               int8_t A, int8_t B, int target_cost) noexcept;
};