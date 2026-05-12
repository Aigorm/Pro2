#include "lib.h"
#include <algorithm>
#include <queue>
#include <functional>
#define pb push_back

void Train::calculate() noexcept
{
    std::vector<std::vector<bool>> x_map(27, std::vector<bool>(27, false));
    
    initialize_x_edges(x_map);

    if (!is_problem_solvable(x_map)) {
        this->solvable = false;
        this->calculated = true;
        return;
    }

    perform_weight_balancing(x_map);

    finalize_unused_edges(x_map);

    this->solvable = true;
    this->calculated = true;
}

DijkstraResult Train::run_dijkstra(int8_t ignore_u, int8_t ignore_v) const noexcept
{
    DijkstraResult res;
    res.distance = INT32_MAX;
    res.parent.assign(27, -1);
     
    std::vector<int> dist(27, INT32_MAX);
    std::priority_queue<std::pair<int, int8_t>, 
                        std::vector<std::pair<int, int8_t>>, 
                        std::greater<std::pair<int, int8_t>>> pq;
    
    dist[this->A] = 0;
    pq.push({0, this->A});
    
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        
        if (d > dist[u]) continue;
        
        for (const auto& edge : this->graph[u]) {
            if (edge.cost == INT32_MAX) continue; 
            
            if ((u == ignore_u && edge.to == ignore_v) || (u == ignore_v && edge.to == ignore_u)) {
                continue;
            }
            
            if (dist[u] + edge.cost < dist[edge.to]) {
                dist[edge.to] = dist[u] + edge.cost;
                res.parent[edge.to] = u;
                pq.push({dist[edge.to], edge.to});
            }
        }
    }

    res.distance = dist[this->B];
    return res;
}

void Train::initialize_x_edges(std::vector<std::vector<bool>>& x_map) noexcept 
{
    for (int u = 0; u < 27; ++u) {
        for (auto& edge : this->graph[u]) {
            if (edge.cost == 0) { 
                x_map[u][edge.to] = true;
                edge.cost = INT32_MAX; 
            }
        }
    }
}

void Train::set_all_x_costs(const std::vector<std::vector<bool>>& x_map, int new_cost) noexcept 
{
    for (int u = 0; u < 27; ++u) {
        for (auto& edge : this->graph[u]) {
            if (x_map[u][edge.to]) {
                edge.cost = new_cost;
            }
        }
    }
}

bool Train::is_problem_solvable(const std::vector<std::vector<bool>>& x_map) noexcept 
{
    if (run_dijkstra().distance < this->cost) return false;

    set_all_x_costs(x_map, 1);
    int min_dist = run_dijkstra().distance;
    
    if (min_dist > this->cost || min_dist == INT32_MAX) return false;

    return true; 
}

bool Train::find_first_x_on_path(const std::vector<int8_t>& parent, const std::vector<std::vector<bool>>& x_map, int8_t& out_u, int8_t& out_v) const noexcept 
{
    int8_t curr = this->B;
    while (curr != this->A && curr != -1) {
        int8_t p = parent[curr];
        if (p != -1 && x_map[p][curr]) {
            out_u = p;
            out_v = curr;
            return true;
        }
        curr = p;
    }
    return false;
}

void Train::update_edge_weight(int8_t u, int8_t v, int new_cost) noexcept 
{
    for (auto& edge : this->graph[u]) if (edge.to == v) edge.cost = new_cost;
    for (auto& edge : this->graph[v]) if (edge.to == u) edge.cost = new_cost;
}

int Train::get_edge_cost(int8_t u, int8_t v) const noexcept 
{
    for (const auto& edge : this->graph[u]) if (edge.to == v) return edge.cost;
    return INT32_MAX;
}

void Train::perform_weight_balancing(const std::vector<std::vector<bool>>& x_map) noexcept 
{
    while (true) {
        DijkstraResult res = run_dijkstra();
        if (res.distance == this->cost) break; 

        int8_t u = -1, v = -1;
        if (!find_first_x_on_path(res.parent, x_map, u, v)) break;

        int current_w = get_edge_cost(u, v);
        
        int alt_dist = run_dijkstra(u, v).distance; 
        
        int diff = this->cost - res.distance;
        int jump = 1;
        
        if (alt_dist != INT32_MAX && alt_dist > res.distance) {
            jump = std::max(1, std::min(diff, alt_dist - res.distance));
        } else if (alt_dist == INT32_MAX) {
            jump = diff; 
        }

        update_edge_weight(u, v, current_w + jump);
    }
}

void Train::finalize_unused_edges(const std::vector<std::vector<bool>>& x_map) noexcept 
{
    DijkstraResult res = run_dijkstra(); 
    std::vector<std::vector<bool>> used_x(27, std::vector<bool>(27, false));
    
    int8_t curr = this->B;
    while (curr != this->A && curr != -1) {
        int8_t p = res.parent[curr];
        if (p != -1 && x_map[p][curr]) {
            used_x[p][curr] = true;
            used_x[curr][p] = true;
        }
        curr = p;
    }

    for (int u = 0; u < 27; ++u) {
        for (auto& edge : this->graph[u]) {
            if (x_map[u][edge.to] && !used_x[u][edge.to]) {
                edge.cost = INT32_MAX;
            }
        }
    }
}

void Train::set_cost(const int &A, const int &B, const int &cost) noexcept
{
    this->calculated = false;
    this->solvable = true;
    this->A = A;
    this->B = B;
    this->cost = cost;
}

void Train::add_path(const int8_t &node_a, const int8_t &node_b, const int &cost) noexcept
{
    this->calculated = false;
    this->solvable = true;
    this->graph[node_a].pb(node(node_b, cost));
    this->graph[node_b].pb(node(node_a, cost));
}

void Train::parse_input(const std::vector<std::string> &lines) noexcept
{
    this->output = lines; 
    this->calculated = false;
    this->solvable = true;

    std::string target_line = "";
    
    for (int i = lines.size() - 1; i >= 0; --i) {
        if (lines[i].find("wymagany") != std::string::npos) {
            target_line = lines[i];
            break;
        }
    }

    char start_node = '\0';
    char end_node = '\0';
    std::string cost_str = "";

    for (char c : target_line) {
        if (isupper(c)) {
            if (start_node == '\0') {
                start_node = c;
            } else if (end_node == '\0') {
                end_node = c;
            }
        } else if (isdigit(c)) {
            cost_str += c;
        }
    }

    if (start_node != '\0' && end_node != '\0' && !cost_str.empty()) {
        this->set_cost(start_node - 'A', end_node - 'A', std::stoi(cost_str));
    }
    
    for (int y = 0; y < lines.size(); ++y) {
        for (int x = 0; x < lines[y].size(); ++x) {
            char node_u = lines[y][x];
            
            if (!isupper(node_u)) continue;
            
            int u = node_u - 'A';
            
            int c = x + 1;
            std::string weight_str = "";
            while (c < lines[y].size()) {
                char ch = lines[y][c];
                if (isupper(ch)) {
                    if (!weight_str.empty()) {
                        int w = (weight_str == "x") ? 0 : std::stoi(weight_str);
                        this->add_path(u, ch - 'A', w);
                    }
                    break;
                } else if (isdigit(ch) || ch == 'x') {
                    weight_str += ch;
                } else if (ch != '-' && ch != ' ') {
                    break;
                }
                c++;
            }
            
            int r = y + 1;
            weight_str = "";
            while (r < lines.size() && x < lines[r].size()) {
                char ch = lines[r][x];
                if (isupper(ch)) {
                    if (!weight_str.empty()) {
                        int w = (weight_str == "x") ? 0 : std::stoi(weight_str);
                        this->add_path(u, ch - 'A', w);
                    }
                    break;
                } else if (isdigit(ch) || ch == 'x') {
                    weight_str += ch;
                } else if (ch != '|' && ch != ' ') {
                    break;
                }
                r++;
            }
        }
    }
}

void Train::set_output()
{
    if (!calculated) {
        this->calculate();
    }
    if (!this->solvable) {
        output = {"brak rozwiązania"};
        return;
    }
    if (this->output.empty()) {
        return;
    }

    struct Replacement { int col, len; std::string str; };
    std::vector<std::vector<Replacement>> replacements(this->output.size());

    for (int y = 0; y < this->output.size(); ++y) {
        for (int x = 0; x < this->output[y].size(); ++x) {
            char node_u = this->output[y][x];
            if (!isupper(node_u)) continue;
            int u = node_u - 'A';
            
            int c = x + 1;
            int w_start = -1;
            std::string weight_str = "";
            while (c < this->output[y].size()) {
                char ch = this->output[y][c];
                if (isupper(ch)) {
                    if (!weight_str.empty()) {
                        int v = ch - 'A';
                        int final_cost = -1;
                        
                        for (auto& edge : this->graph[u]) { 
                            if (edge.to == v) { final_cost = edge.cost; break; } 
                        }
                        
                        std::string new_w = (final_cost == INT32_MAX || final_cost == 0) ? "x" : std::to_string(final_cost);
                        if (new_w != weight_str) {
                            replacements[y].push_back({w_start, (int)weight_str.length(), new_w});
                        }
                    }
                    break;
                } else if (isdigit(ch) || ch == 'x') {
                    if (w_start == -1) w_start = c;
                    weight_str += ch;
                } else if (ch != '-' && ch != ' ') {
                    break;
                }
                c++;
            }
            
            int r = y + 1;
            int w_row = -1;
            weight_str = "";
            while (r < this->output.size() && x < this->output[r].size()) {
                char ch = this->output[r][x];
                if (isupper(ch)) {
                    if (!weight_str.empty()) {
                        int v = ch - 'A';
                        int final_cost = -1;
                        for (auto& edge : this->graph[u]) { 
                            if (edge.to == v) { final_cost = edge.cost; break; } 
                        }
                        
                        std::string new_w = (final_cost == INT32_MAX || final_cost == 0) ? "x" : std::to_string(final_cost);
                        if (new_w != weight_str) {
                            replacements[w_row].push_back({x, (int)weight_str.length(), new_w});
                        }
                    }
                    break;
                } else if (isdigit(ch) || ch == 'x') {
                    if (w_row == -1) w_row = r;
                    weight_str += ch;
                } else if (ch != '|' && ch != ' ') {
                    break;
                }
                r++;
            }
        }
    }

    for (int y = 0; y < this->output.size(); ++y) {
        std::sort(replacements[y].begin(), replacements[y].end(), 
                  [](const Replacement& a, const Replacement& b) { return a.col > b.col; });
        
        for (const auto& rep : replacements[y]) {
            this->output[y].replace(rep.col, rep.len, rep.str);
        }
    }
}

std::vector<std::string> Train::get_output()
{    
    if (this->output.empty()) {
        this->set_output();
    }
    return this->output;
}

std::vector<std::vector<node>> Train::get_graph() const noexcept
{    
    return this->graph;
}

std::ostream& operator<<(std::ostream& os, const Train& train) 
{
    if (train.output.empty()) {
        return os;
    }

    for (size_t i = 0; i < train.output.size(); ++i) {
        os << train.output[i];
        
        if (i != train.output.size() - 1) {
            os << '\n';
        }
    }
    
    return os;
}