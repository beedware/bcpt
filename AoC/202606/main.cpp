#include <bits/stdc++.h>
using namespace std;

#define sz(x) (int)(x).size()
#define rep(i, a, b) for (int i = a; i < (b); ++i)

pair<int, vector<int>> parse(const string& token) {
    size_t pos = token.find('-');
    int u = stoi(token.substr(0, pos));

    vector<int> neighbours;
    stringstream ss(token.substr(pos + 1));

    string neighbour;
    while (getline(ss, neighbour, ','))
        neighbours.push_back(stoi(neighbour));

    return {u, neighbours};
}

int get_mid(map<int, set<int>>& adj) {
    queue<int> q;
    set<int> vis;

    for (auto [u, neighbours] : adj) {
        if (sz(neighbours) < 4) {
            q.push(u);
            vis.insert(u);
        }
    } 

    int mid = -1;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        mid = u;
        for (int v : adj[u]) {
            if (vis.contains(v)) continue;
            q.push(v);
            vis.insert(v);
        }
    }

    return mid;
}

map<int, int> distances(const map<int, set<int>>& adj, int start) {
    map<int, int> dist{{start, 0}};
    queue<int> q;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj.at(u)) {
            if (dist.contains(v)) continue;
            dist[v] = dist[u] + 1;
            q.push(v);
        }
    }

    return dist;
}

pair<int, int> orient(pair<int, int> offset, pair<int, int> anchor, bool swap_axes, int sign_x, int sign_y) {
    auto [x, y] = offset;
    auto [anchor_x, anchor_y] = anchor;
    if (swap_axes) swap(x, y);
    return {anchor_x + sign_x * x, anchor_y + sign_y * y};
}

pair<int, int> get_position(const map<int, set<int>>& adj, const array<pair<int, int>, 3>& anchors, int target) {
    vector<int> corners;
    for (const auto& [u, neighbours] : adj) {
        if (sz(neighbours) == 2) corners.push_back(u);
    }
    if (sz(corners) != 4) return {-1, -1};

    int origin = corners[0];
    auto from_origin = distances(adj, origin);

    int next_corner = corners[1];
    rep(i, 2, sz(corners)) {
        if (from_origin.at(corners[i]) < from_origin.at(next_corner))
            next_corner = corners[i];
    }
    auto from_next = distances(adj, next_corner);
    int side = from_origin.at(next_corner);

    array<int, 4> ids{1, 2, 3, target};
    array<pair<int, int>, 4> offsets;
    rep(i, 0, sz(ids)) {
        int id = ids[i];
        int x = (from_origin.at(id) - from_next.at(id) + side) / 2;
        offsets[i] = {x, from_origin.at(id) - x};
    }
    auto [origin_x, origin_y] = offsets[0];
    rep(i, 1, sz(offsets)) {
        auto& [x, y] = offsets[i];
        x -= origin_x;
        y -= origin_y;
    }

    for (bool swap_axes : {false, true}) {
        for (int sign_x : {-1, 1}) {
            for (int sign_y : {-1, 1}) {
                if (orient(offsets[1], anchors[0], swap_axes, sign_x, sign_y) == anchors[1] &&
                    orient(offsets[2], anchors[0], swap_axes, sign_x, sign_y) == anchors[2])
                    return orient(offsets[3], anchors[0], swap_axes, sign_x, sign_y);
            }
        }
    }

    return {-1, -1};
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    map<int, set<int>> adj;

    string token;    
    while (cin >> token) {
        auto [u, neighbours] = parse(token);
        for (int neighbour : neighbours) {
            adj[u].insert(neighbour);
            adj[neighbour].insert(u);
        }
    }

    cout << get_mid(adj) << endl;

    bool example = sz(adj) == 9;
    array<pair<int, int>, 3> anchors = example
        ? array<pair<int, int>, 3>{{{11, 20}, {10, 22}, {12, 20}}}
        : array<pair<int, int>, 3>{{{47, 30}, {29, 59}, {56, 35}}};
    auto [x, y] = get_position(adj, anchors, example ? 7 : 2026);
    cout << x << ',' << y << '\n';

    return 0;
}
