#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct flow_edge {
    int to;
    int reverse;
    int capacity;
    int cost;
};

void add_edge(vector<vector<flow_edge>>& graph, int from, int to, int capacity, int cost) {
    const int forward = graph[from].size();
    const int reverse = graph[to].size();
    graph[from].push_back({to, reverse, capacity, cost});
    graph[to].push_back({from, forward, 0, -cost});
}

ll minimum_cost(vector<vector<flow_edge>>& graph, int source, int sink, int robots) {
    constexpr ll INFINITY_COST = numeric_limits<ll>::max();
    const int vertices = graph.size();
    vector<ll> potential(vertices), distance(vertices);
    vector<int> previous(vertices), previous_edge(vertices);
    ll total = 0;

    for (int sent = 0; sent < robots; ++sent) {
        fill(distance.begin(), distance.end(), INFINITY_COST);
        using queue_entry = pair<ll, int>;
        priority_queue<queue_entry, vector<queue_entry>, greater<queue_entry>> queue;
        distance[source] = 0;
        queue.emplace(0, source);

        while (!queue.empty()) {
            const auto [cost, from] = queue.top();
            queue.pop();
            if (cost != distance[from])
                continue;

            for (int i = 0; i < ssize(graph[from]); ++i) {
                const auto& edge = graph[from][i];
                if (edge.capacity == 0)
                    continue;
                const ll next = cost + edge.cost + potential[from] - potential[edge.to];
                if (next >= distance[edge.to])
                    continue;
                distance[edge.to] = next;
                previous[edge.to] = from;
                previous_edge[edge.to] = i;
                queue.emplace(next, edge.to);
            }
        }

        if (distance[sink] == INFINITY_COST)
            return -1;

        for (int v = 0; v < vertices; ++v)
            if (distance[v] != INFINITY_COST)
                potential[v] += distance[v];

        for (int to = sink; to != source; to = previous[to]) {
            auto& edge = graph[previous[to]][previous_edge[to]];
            --edge.capacity;
            ++graph[to][edge.reverse].capacity;
            total += edge.cost;
        }
    }
    return total;
}

enum direction { UP, RIGHTWARD, DOWN, LEFTWARD };
constexpr int DR[] = {-1, 0, 1, 0};
constexpr int DC[] = {0, 1, 0, -1};

struct region_map {
    vector<array<int, 4>> step;
    vector<int> robots, shelters;
};

region_map make_region(const vector<string>& grid) {
    region_map region;
    vector<vector<int>> cells(grid.size());
    for (int row = 0; row < ssize(grid); ++row) {
        cells[row].resize(grid[row].size(), -1);
        for (int col = 0; col < ssize(grid[row]); ++col) {
            if (grid[row][col] == '#')
                continue;
            const int cell = region.step.size();
            cells[row][col] = cell;
            region.step.push_back({cell, cell, cell, cell});
            if (grid[row][col] == '@')
                region.robots.push_back(cell);
            if (grid[row][col] == 'S')
                region.shelters.push_back(cell);
        }
    }

    for (int row = 0; row < ssize(grid); ++row) {
        for (int col = 0; col < ssize(grid[row]); ++col) {
            const int cell = cells[row][col];
            if (cell == -1)
                continue;
            for (int dir = 0; dir < 4; ++dir) {
                const int r = row + DR[dir], c = col + DC[dir];
                if (r >= 0 && r < ssize(cells) && c >= 0 && c < ssize(cells[r]) && cells[r][c] != -1)
                    region.step[cell][dir] = cells[r][c];
            }
        }
    }
    return region;
}

ll region_cost(const region_map& region) {
    const int vertices = region.step.size();
    const int robots = region.robots.size();
    const int source = vertices;
    const int sink = vertices + 1;
    vector<vector<flow_edge>> graph(vertices + 2);
    for (int cell : region.robots)
        add_edge(graph, source, cell, 1, 0);
    for (int cell : region.shelters)
        add_edge(graph, cell, sink, 1, 0);
    for (int cell = 0; cell < vertices; ++cell)
        for (int neighbor : region.step[cell])
            if (neighbor != cell)
                add_edge(graph, cell, neighbor, robots, 1);
    return minimum_cost(graph, source, sink, robots);
}

vector<int> shelter_distances(const region_map& region) {
    vector<int> distance(region.step.size(), -1);
    vector<int> pending = region.shelters;
    for (int cell : pending)
        distance[cell] = 0;
    for (size_t i = 0; i < pending.size(); ++i) {
        const int cell = pending[i];
        for (int next : region.step[cell]) {
            if (distance[next] != -1)
                continue;
            distance[next] = distance[cell] + 1;
            pending.push_back(next);
        }
    }
    return distance;
}

struct area {
    vector<int> cells, shelters;
};

vector<area> separate_areas(const region_map& region, const vector<int>& nearest, vector<int>& local) {
    vector<area> areas;
    for (int start : region.robots) {
        if (local[start] != -1)
            return {};
        areas.push_back({{start}, {}});
        auto& [cells, shelters] = areas.back();
        local[start] = 0;
        for (size_t i = 0; i < cells.size(); ++i) {
            const int cell = cells[i];
            if (nearest[cell] == 0)
                shelters.push_back(i);
            for (int next : region.step[cell]) {
                if (local[next] != -1)
                    continue;
                local[next] = cells.size();
                cells.push_back(next);
            }
        }
    }
    return areas;
}

using predecessor_table = vector<array<array<int, 2>, 4>>;

predecessor_table reverse_steps(const region_map& region, const vector<int>& local) {
    predecessor_table previous(region.step.size());
    for (int cell = 0; cell < ssize(region.step); ++cell) {
        for (int dir = 0; dir < 4; ++dir) {
            const int behind = region.step[cell][(dir + 2) % 4];
            previous[cell][dir] = {
                region.step[cell][dir] == cell ? local[cell] : -1,
                behind != cell ? local[behind] : -1,
            };
        }
    }
    return previous;
}

struct pair_distance_table {
    int first, second;
    size_t width;
    vector<int> distance;
};

pair_distance_table pair_distances(int first, int second, const vector<area>& areas, const predecessor_table& previous) {
    const auto& a = areas[first];
    const auto& b = areas[second];
    const size_t width = b.cells.size();
    pair_distance_table pair{first, second, width, vector<int>(a.cells.size() * width, -1)};
    vector<size_t> pending;
    for (int x : a.shelters) {
        for (int y : b.shelters) {
            const size_t state = x * width + y;
            pair.distance[state] = 0;
            pending.push_back(state);
        }
    }
    for (size_t i = 0; i < pending.size(); ++i) {
        const size_t state = pending[i];
        const int x = a.cells[state / width], y = b.cells[state % width];
        for (int dir = 0; dir < 4; ++dir) {
            for (int px : previous[x][dir]) {
                if (px == -1)
                    continue;
                for (int py : previous[y][dir]) {
                    if (py == -1)
                        continue;
                    const size_t next = px * width + py;
                    if (pair.distance[next] != -1)
                        continue;
                    pair.distance[next] = pair.distance[state] + 1;
                    pending.push_back(next);
                }
            }
        }
    }
    return pair;
}

int broadcast_bound(const vector<int>& positions, const vector<int>& nearest,
                    const vector<int>& local, const vector<pair_distance_table>& pairs) {
    int bound = 0;
    for (int cell : positions) {
        if (nearest[cell] < 0)
            return -1;
        bound = max(bound, nearest[cell]);
    }
    for (const auto& pair : pairs) {
        const size_t state = local[positions[pair.first]] * pair.width + local[positions[pair.second]];
        if (pair.distance[state] < 0)
            return -1;
        bound = max(bound, pair.distance[state]);
    }
    return bound;
}

ll broadcast_cost(const region_map& region) {
    const auto nearest = shelter_distances(region);
    vector<int> local(region.step.size(), -1);
    const auto areas = separate_areas(region, nearest, local);
    const bool independent = !areas.empty();
    vector<pair_distance_table> pairs;
    if (independent && areas.size() > 1) {
        const auto previous = reverse_steps(region, local);
        size_t remaining_states = 4'000'000;
        for (int i = 0; i < ssize(areas); ++i) {
            for (int j = i + 1; j < ssize(areas); ++j) {
                const size_t height = areas[i].cells.size(), width = areas[j].cells.size();
                if (height > remaining_states / width)
                    continue;
                pairs.push_back(pair_distances(i, j, areas, previous));
                remaining_states -= height * width;
            }
        }
    }

    const int initial = broadcast_bound(region.robots, nearest, local, pairs);
    if (initial < 0)
        return -1;
    if (region.robots.size() <= 1 || (!pairs.empty() && region.robots.size() == 2))
        return initial;

    using position_costs = map<vector<int>, ll>;
    struct search_entry {
        ll priority;
        int remaining;
        const position_costs::value_type* state;
        bool operator>(const search_entry& other) const {
            return tie(priority, remaining) > tie(other.priority, other.remaining);
        }
    };
    position_costs best{{region.robots, 0}};
    priority_queue<search_entry, vector<search_entry>, greater<search_entry>> pending;
    pending.push({initial, initial, &*best.begin()});
    vector<bool> occupied(region.step.size());
    while (!pending.empty()) {
        const auto [priority, remaining, state] = pending.top();
        pending.pop();
        const auto& [positions, cost] = *state;
        if (priority - remaining != cost)
            continue;
        if (remaining == 0)
            return cost;

        for (int dir = 0; dir < 4; ++dir) {
            auto next = positions;
            if (independent) {
                for (auto& cell : next)
                    cell = region.step[cell][dir];
            } else {
                for (int cell : positions)
                    occupied[cell] = true;
                const bool ascending = dir == UP || dir == LEFTWARD;
                for (size_t i = 0; i < next.size(); ++i) {
                    auto& cell = next[ascending ? i : next.size() - 1 - i];
                    const int dest = region.step[cell][dir];
                    if (occupied[dest])
                        continue;
                    occupied[cell] = false;
                    occupied[dest] = true;
                    cell = dest;
                }
                for (int cell : next)
                    occupied[cell] = false;
                sort(next.begin(), next.end());
            }
            const ll next_cost = cost + 1;
            const auto known = best.find(next);
            if (known != best.end() && known->second <= next_cost)
                continue;
            const int bound = broadcast_bound(next, nearest, local, pairs);
            if (bound < 0)
                continue;
            const auto entry = best.insert_or_assign(std::move(next), next_cost).first;
            pending.push({next_cost + bound, bound, &*entry});
        }
    }
    return -1;
}

constexpr unsigned BASE = 1000000000;

void multiply(vector<unsigned>& answer, ll cost) {
    unsigned __int128 carry = 0;
    for (auto& digit : answer) {
        carry += static_cast<unsigned __int128>(digit) * cost;
        digit = carry % BASE;
        carry /= BASE;
    }
    while (carry != 0) {
        answer.push_back(carry % BASE);
        carry /= BASE;
    }
}

void print_answer(vector<unsigned>& answer) {
    while (answer.size() > 1 && answer.back() == 0)
        answer.pop_back();
    cout << answer.back() << setfill('0');
    for (size_t i = answer.size() - 1; i > 0; --i)
        cout << setw(9) << answer[i - 1];
    cout << '\n';
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    vector<unsigned> part_one{1}, part_two{1};
    while (cin) {
        vector<string> grid;
        for (string line; getline(cin, line);) {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();
            if (line.empty())
                break;
            grid.push_back(std::move(line));
        }
        if (grid.empty())
            continue;

        const auto region = make_region(grid);
        const ll individual = region_cost(region);
        const ll broadcast = individual < 0 ? -1 : broadcast_cost(region);
        if (broadcast < 0) {
            cerr << "A region has no solution\n";
            return 1;
        }
        multiply(part_one, individual);
        multiply(part_two, broadcast);
    }
    print_answer(part_one);
    print_answer(part_two);
    return 0;
}
