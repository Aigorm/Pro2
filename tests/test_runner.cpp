#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <climits>
#include <string>

#include "generator.h"
#include "checker.h"
#include "lib.h"

bool IsSolvable(const std::vector<std::vector<Edge>>& test_graph, int8_t A, int8_t B, int target_cost) 
{
    auto run_dijkstra = [&](bool use_unknowns) -> int {
        std::vector<int> dist(27, INT32_MAX);
        std::priority_queue<std::pair<int, int8_t>, 
                            std::vector<std::pair<int, int8_t>>, 
                            std::greater<std::pair<int, int8_t>>> pq;
        
        dist[A] = 0;
        pq.push({0, A});
        
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            
            if (d > dist[u]) continue;
            
            for (const auto& edge : test_graph[u]) {
                int w = edge.cost;
                if (w == 0) {
                    if (!use_unknowns) continue;
                    w = 1; 
                }
                
                if (dist[u] + w < dist[edge.to]) {
                    dist[edge.to] = dist[u] + w;
                    pq.push({dist[edge.to], edge.to});
                }
            }
        }
        return dist[B];
    };

    int min_possible = run_dijkstra(true);
    int max_possible = run_dijkstra(false);

    return (min_possible <= target_cost) && (max_possible >= target_cost);
}


int main() 
{
    constexpr unsigned int SEED = 42; 
    constexpr int NUM_TESTS = 10000;

    std::cout << "Rozpoczynam automatyczne testy grafow...\n";
    std::cout << "Seed: " << SEED << ", Liczba testow: " << NUM_TESTS << "\n\n";

    GraphGenerator gen(SEED, NUM_TESTS);
    int passed_tests = 0;

    while (gen.HasNext()) 
    {
        TestCase test = gen.GenerateNext();
        Train train;

        int8_t start_idx = test.start_node - 'A';
        int8_t end_idx = test.end_node - 'A';
        
        train.set_cost(start_idx, end_idx, test.target_cost);

        for (int8_t u = 0; u < test.num_nodes; ++u) {
            for (const auto& edge : test.graph[u]) {
                if (u < edge.to) {
                    train.add_path(u, edge.to, edge.cost);
                }
            }
        }

        bool expected_solvable = IsSolvable(test.graph, start_idx, end_idx, test.target_cost);

        train.calculate();

        bool passed = true;
        std::string fail_reason = "";
        
        auto out = train.get_output(); 
        bool reported_impossible = (!out.empty() && out[0] == "brak rozwiązania");

        if (expected_solvable && reported_impossible) 
        {
            passed = false;
            fail_reason = "Algorytm zglosil 'brak rozwiazania', ale rozwiazanie istnieje!";
        } 
        else if (!expected_solvable && !reported_impossible) 
        {
            passed = false;
            fail_reason = "Algorytm znalazl rozwiazanie, ale problem jest matematycznie niemozliwy!";
        } 
        else if (expected_solvable && !reported_impossible) 
        {
            std::vector<std::vector<node>> final_graph = train.get_graph();
            if (!Checker::VerifySolution(final_graph, start_idx, end_idx, test.target_cost)) {
                passed = false;
                fail_reason = "Algorytm zmodyfikowal graf niepoprawnie (Dijkstra w Checkerze nie zwrocil Q lub wagi sa bledne).";
            }
        }

        if (!passed) 
        {
            std::cerr << "\n!!! ZNALEZIONO BLAD W TESCIE NR " << passed_tests + 1 << " !!!\n";
            std::cerr << "Powod: " << fail_reason << "\n";
            std::cerr << "Dane zostały zapisane w error_log.txt.\n";

            std::ofstream err_file("error_log.txt");
            if (err_file.is_open()) 
            {
                err_file << "Blad w tescie nr " << passed_tests + 1 << "\n";
                err_file << "Powod: " << fail_reason << "\n";
                err_file << "Start: " << test.start_node << " | Cel: " << test.end_node 
                         << " | Wymagany koszt (Q): " << test.target_cost << "\n";
                err_file << "Oczekiwano rozwiazania (Ground Truth): " << (expected_solvable ? "TAK" : "NIE") << "\n";
                err_file << "Algorytm zglosil 'brak rozwiazania': " << (reported_impossible ? "TAK" : "NIE") << "\n\n";
                
                err_file << "--- STRUKTURA GRAFU POCZATKOWEGO ---\n";
                for (int8_t u = 0; u < test.num_nodes; ++u) {
                    for (const auto& edge : test.graph[u]) {
                        if (u < edge.to) {
                            err_file << (char)('A' + u) 
                                     << (edge.cost == 0 ? " -x- " : " -" + std::to_string(edge.cost) + "- ") 
                                     << (char)('A' + edge.to) << "\n";
                        }
                    }
                }
                err_file.close();
            }
            return 1;
        }

        passed_tests++;
        
        if (passed_tests % 100 == 0) {
            std::cout << "\rWykonano testow: " << passed_tests << " / " << NUM_TESTS << std::flush;
        }
    }

    std::cout << "\rWykonano testow: " << passed_tests << " / " << NUM_TESTS << " \n";
    std::cout << "\nWSPANIALE! Wszystkie testy zaliczone!\n";

    return 0;
}