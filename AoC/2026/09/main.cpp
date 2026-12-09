#include <bits/stdc++.h>
using namespace std;

constexpr unsigned north = 1 << 0;
constexpr unsigned east = 1 << 1;
constexpr unsigned south = 1 << 2;
constexpr unsigned west = 1 << 3;

constexpr string_view tiles = "|-F7LJ#";
constexpr unsigned connections[] = {
    north | south, east | west, south | east, south | west,
    north | east, north | west, 0,
};
constexpr int print_times[] = {2, 3, 5, 7, 11, 13, 0};
constexpr int dr[] = {-1, 0, 1, 0};
constexpr int dc[] = {0, 1, 0, -1};

bool inside(const vector<string>& grid, int row, int col) {
    return row >= 0 && row < ssize(grid) && col >= 0 && col < ssize(grid[row]);
}

void try_repair(vector<string>& grid, queue<pair<int, int>>& repaired, int row, int col) {
    if (!inside(grid, row, col) || grid[row][col] != '.')
        return;

    unsigned required = 0;
    unsigned possible = 0;
    for (int dir = 0; dir < 4; ++dir) {
        const int nr = row + dr[dir];
        const int nc = col + dc[dir];
        if (!inside(grid, nr, nc))
            continue;

        const char neighbor = grid[nr][nc];
        const unsigned side = 1u << dir;
        const unsigned opposite = 1u << ((dir + 2) % 4);
        if (neighbor == '.') {
            possible |= side;
        } else if (connections[tiles.find(neighbor)] & opposite) {
            required |= side;
            possible |= side;
        }
    }

    unsigned shape;
    if (popcount(required) == 2)
        shape = required;
    else if (popcount(possible) == 2)
        shape = possible;
    else
        return;

    const auto tile = find(begin(connections), end(connections), shape);
    grid[row][col] = tiles[tile - begin(connections)];
    repaired.emplace(row, col);
}

void repair(vector<string>& grid) {
    const int height = grid.size();
    const int width = grid.front().size();
    queue<pair<int, int>> repaired;
    for (int row = 0; row < height; ++row)
        for (int col = 0; col < width; ++col)
            try_repair(grid, repaired, row, col);

    while (!repaired.empty()) {
        const auto [row, col] = repaired.front();
        repaired.pop();
        for (int dir = 0; dir < 4; ++dir)
            try_repair(grid, repaired, row + dr[dir], col + dc[dir]);
    }
}

struct Cell {
    unsigned required = 0;
    unsigned possible = 0;
    int endpoint = 0;
};

struct CircuitState {
    array<int, 4> step;
    vector<Cell> cells;
    int traces = 0;
    int edges = 0;
    vector<int> pending;
    vector<pair<int, Cell>> history;
};

void save_cell(CircuitState& state, int cell) {
    state.history.emplace_back(cell, state.cells[cell]);
}

bool exclude_edge(CircuitState& state, int cell, int dir) {
    const unsigned side = 1u << dir;
    auto& cells = state.cells;
    if (cells[cell].required & side)
        return false;
    if (!(cells[cell].possible & side))
        return true;

    const int neighbor = cell + state.step[dir];
    save_cell(state, cell);
    save_cell(state, neighbor);
    cells[cell].possible &= ~side;
    cells[neighbor].possible &= ~(1u << ((dir + 2) % 4));
    state.pending.push_back(cell);
    state.pending.push_back(neighbor);
    return true;
}

bool include_edge(CircuitState& state, int cell, int dir) {
    const unsigned side = 1u << dir;
    const int neighbor = cell + state.step[dir];
    auto& cells = state.cells;
    if (cells[cell].required & side)
        return true;
    if (!(cells[cell].possible & side) || popcount(cells[cell].required) == 2 ||
        popcount(cells[neighbor].required) == 2)
        return false;

    const int first = cells[cell].endpoint;
    const int last = cells[neighbor].endpoint;
    if (first == neighbor && state.edges != state.traces - 1)
        return false;

    save_cell(state, cell);
    save_cell(state, neighbor);
    cells[cell].required |= side;
    cells[neighbor].required |= 1u << ((dir + 2) % 4);
    ++state.edges;
    state.pending.push_back(cell);
    state.pending.push_back(neighbor);

    if (first != neighbor) {
        save_cell(state, first);
        save_cell(state, last);
        cells[first].endpoint = last;
        cells[last].endpoint = first;
        if (state.edges < state.traces - 1) {
            for (int d = 0; d < 4; ++d)
                if (first + state.step[d] == last && !(cells[first].required & (1u << d)))
                    return exclude_edge(state, first, d);
        }
    }
    return true;
}

bool propagate(CircuitState& state) {
    while (!state.pending.empty()) {
        const int cell = state.pending.back();
        state.pending.pop_back();
        const unsigned required = state.cells[cell].required;
        const unsigned possible = state.cells[cell].possible;
        const bool fixed = popcount(required) == 2;
        if (popcount(possible) < 2)
            return false;
        if (!fixed && popcount(possible) > 2)
            continue;

        for (unsigned undecided = possible & ~required; undecided; undecided &= undecided - 1) {
            const int dir = countr_zero(undecided);
            const bool ok = fixed ? exclude_edge(state, cell, dir) : include_edge(state, cell, dir);
            if (!ok)
                return false;
        }
    }
    return true;
}

bool search_circuit(CircuitState& state, int cell) {
    if (state.edges == state.traces)
        return true;
    const auto& cells = state.cells;
    while (cells[cell].possible == cells[cell].required)
        ++cell;

    const int dir = countr_zero(cells[cell].possible & ~cells[cell].required);
    const size_t checkpoint = state.history.size();
    const int saved_edges = state.edges;
    if (include_edge(state, cell, dir) && propagate(state) && search_circuit(state, cell))
        return true;

    state.pending.clear();
    while (state.history.size() > checkpoint) {
        const auto [index, previous] = state.history.back();
        state.cells[index] = previous;
        state.history.pop_back();
    }
    state.edges = saved_edges;
    return exclude_edge(state, cell, dir) && propagate(state) && search_circuit(state, cell);
}

bool complete_circuit(vector<string>& grid) {
    const int stride = grid.front().size() + 2;
    CircuitState state;
    state.step = {-stride, 1, stride, -1};
    state.cells.resize((grid.size() + 2) * stride);

    vector<unsigned> allowed(state.cells.size());
    for (int row = 0; row < ssize(grid); ++row) {
        for (int col = 0; col < ssize(grid[row]); ++col) {
            const int cell = (row + 1) * stride + col + 1;
            const char tile = grid[row][col];
            allowed[cell] = tile == '.' ? north | east | south | west
                                        : connections[tiles.find(tile)];
            if (allowed[cell]) {
                ++state.traces;
                state.cells[cell].endpoint = cell;
                state.pending.push_back(cell);
            }
        }
    }

    for (int cell : state.pending) {
        for (int dir = 0; dir < 4; ++dir) {
            if ((allowed[cell] & (1u << dir)) &&
                (allowed[cell + state.step[dir]] & (1u << ((dir + 2) % 4))))
                state.cells[cell].possible |= 1u << dir;
        }
    }

    if (!propagate(state))
        return false;
    state.history.clear();
    if (!search_circuit(state, 0))
        return false;

    for (int row = 0; row < ssize(grid); ++row) {
        for (int col = 0; col < ssize(grid[row]); ++col) {
            const int cell = (row + 1) * stride + col + 1;
            const auto tile = find(begin(connections), end(connections), state.cells[cell].required);
            grid[row][col] = tiles[tile - begin(connections)];
        }
    }
    return true;
}

long long print_time(const vector<string>& grid) {
    long long total = 0;
    for (int row = 0; row < ssize(grid); ++row) {
        for (int col = 0; col < ssize(grid[row]); ++col) {
            const auto tile = tiles.find(grid[row][col]);
            if (tile != string_view::npos)
                total += print_times[tile] * (1LL + row + 1000LL * col);
        }
    }
    return total;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    vector<string> grid;
    string token;
    while (cin >> token) grid.push_back(token);
    if (grid.empty())
        return 0;

    repair(grid);
    cout << print_time(grid) << '\n';

    if (!complete_circuit(grid)) {
        cerr << "No single circuit found\n";
        return 1;
    }
    cout << print_time(grid) << '\n';
}
