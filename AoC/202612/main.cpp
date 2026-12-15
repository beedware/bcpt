#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<ll, ll> cell;
typedef tuple<int, int, ll> edge;
typedef vector<vector<pair<int, ll>>> graph;
typedef vector<string> grid;

constexpr ll inf = numeric_limits<ll>::max();

struct room_summary {
    ll size;
    vector<cell> doors;
    vector<edge> paths;
};

void connect(graph& g, int u, int v, ll weight) {
    g[u].emplace_back(v, weight);
    g[v].emplace_back(u, weight);
}

room_summary summarize(ll size, const graph& g, const vector<pair<int, cell>>& boundary) {
    room_summary result{size, {}, {}};
    vector<int> door_ids(boundary.size(), -1);
    auto get_door = [&](int i) {
        if (door_ids[i] == -1) {
            door_ids[i] = result.doors.size();
            result.doors.push_back(boundary[i].second);
        }
        return door_ids[i];
    };

    for (int i = 0; i < (int)boundary.size(); ++i) {
        auto [r, c] = boundary[i].second;
        if ((r == 0 || r == size - 1) && (c == 0 || c == size - 1)) get_door(i);
    }

    for (int i = 0; i + 1 < (int)boundary.size(); ++i) {
        vector<ll> dist(g.size(), inf);
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> queue;
        int start = boundary[i].first;
        dist[start] = 0;
        queue.emplace(0, start);
        while (!queue.empty()) {
            auto [d, u] = queue.top();
            queue.pop();
            if (d != dist[u]) continue;
            for (auto [v, weight] : g[u]) {
                if (d + weight < dist[v]) {
                    dist[v] = d + weight;
                    queue.emplace(dist[v], v);
                }
            }
        }

        for (int j = i + 1; j < (int)boundary.size(); ++j) {
            ll d = dist[boundary[j].first];
            if (d != inf) result.paths.emplace_back(get_door(i), get_door(j), d);
        }
    }
    return result;
}

bool on_boundary(ll size, ll r, ll c) {
    return r == 0 || c == 0 || r == size - 1 || c == size - 1;
}

room_summary mundane(const grid& layout) {
    int n = layout.size();
    graph g(n * n);
    vector<pair<int, cell>> boundary;
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < n; ++c) {
            if (layout[r][c] != '.') continue;
            int u = r * n + c;
            if (on_boundary(n, r, c)) boundary.emplace_back(u, cell{r, c});
            if (r + 1 < n && layout[r + 1][c] == '.') connect(g, u, u + n, 1);
            if (c + 1 < n && layout[r][c + 1] == '.') connect(g, u, u + 1, 1);
        }
    }
    return summarize(n, g, boundary);
}

room_summary expand(const grid& layout, const map<char, room_summary>& rooms) {
    ll child_size = rooms.at(layout[0][0]).size;
    ll size = child_size * layout.size();
    graph g;
    map<cell, int> doors;
    vector<pair<int, cell>> boundary;

    for (int r = 0; r < (int)layout.size(); ++r) {
        for (int c = 0; c < (int)layout[r].size(); ++c) {
            const auto& child = rooms.at(layout[r][c]);
            int offset = g.size();
            g.resize(g.size() + child.doors.size());
            for (int i = 0; i < (int)child.doors.size(); ++i) {
                auto [y, x] = child.doors[i];
                cell pos{r * child_size + y, c * child_size + x};
                doors.emplace(pos, offset + i);
                if (on_boundary(size, pos.first, pos.second)) {
                    boundary.emplace_back(offset + i, pos);
                }
            }
            for (auto [u, v, weight] : child.paths) {
                connect(g, offset + u, offset + v, weight);
            }
        }
    }

    for (auto [pos, u] : doors) {
        auto [r, c] = pos;
        if ((r + 1) % child_size == 0) {
            auto it = doors.find({r + 1, c});
            if (it != doors.end()) connect(g, u, it->second, 1);
        }
        if ((c + 1) % child_size == 0) {
            auto it = doors.find({r, c + 1});
            if (it != doors.end()) connect(g, u, it->second, 1);
        }
    }
    return summarize(size, g, boundary);
}

grid read_grid() {
    string first;
    cin >> first;
    grid layout(first.size());
    layout[0] = first;
    for (int i = 1; i < (int)layout.size(); ++i) cin >> layout[i];
    return layout;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    map<char, grid> layouts;
    map<char, room_summary> rooms;
    for (string label, name; cin >> label >> name;) {
        char type = name[1];
        layouts[type] = read_grid();
        rooms.emplace(type, mundane(read_grid()));
    }

    for (int level = 0; level < 9; ++level) {
        map<char, room_summary> next;
        for (const auto& [type, layout] : layouts) {
            next.emplace(type, expand(layout, rooms));
        }
        rooms = move(next);
    }

    const auto& workshop = rooms.at('T');
    ll answer = workshop.size == 1 && !workshop.doors.empty() ? 0 : inf;
    for (auto [u, v, weight] : workshop.paths) {
        ll left = workshop.doors[u].second, right = workshop.doors[v].second;
        if (left > right) swap(left, right);
        if (left == 0 && right == workshop.size - 1) answer = min(answer, weight);
    }
    cout << (answer == inf ? -1 : answer) << '\n';
    return 0;
}
