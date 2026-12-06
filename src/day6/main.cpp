#include <climits>
import std;
using std::operator""sv;

using Coord = std::pair<int, int>;

struct Graph {
    std::unordered_map<int, std::unordered_set<int>> g;

    void add_edge(int n1, int n2) {
        g[n1].insert(n2);
        g[n2].insert(n1);
    }

    std::vector<int> findCorners() {
        std::unordered_map<int, std::unordered_set<int>> corners;
        std::copy_if(g.begin(), g.end(), std::inserter(corners, corners.end()), [](const auto& kv) {
            return kv.second.size() == 2;
        });

        std::vector<int> ret;
        std::transform(corners.begin(), corners.end(), std::back_inserter(ret), [](auto v) {
            return v.first;
        });

        return ret;
    }

    std::unordered_map<int, int> bfs(int n) {
        std::unordered_map<int, int> visited;
        visited[n] = 0;
        std::deque<Coord> queue = {{0, n}};

        while (not queue.empty()) {
            auto node = queue.front();
            queue.pop_front();

            for (auto neighbor : g[node.second]) {
                if (not visited.contains(neighbor)) {
                    visited[neighbor] = node.first + 1;
                    queue.push_back({node.first + 1, neighbor});
                }
            }
        }

        return visited;
    }
};

int manhattan(Coord p1, Coord p2) {
    return std::abs(p1.first - p2.first) + std::abs(p1.second - p2.second);
}

int main(int, char* argv[]) {
    std::ifstream f(argv[1]);
    if (not f.is_open())
        std::abort();

    std::string l;
    Graph g;
    int max = 0;

    while (std::getline(f, l)) {
        auto pos = l.find("-");
        int lhs = std::stoi(std::string(l).substr(0, pos));
        if (lhs > max)
            max = lhs;

        std::string_view rhs = std::string_view(l).substr(pos + 1);

        for (const auto n : std::views::split(rhs, ","sv)) {
            int other = std::stoi(std::string(n.begin(), n.end()));
            g.add_edge(lhs, other);
        }
    }

    std::vector<int> corners = g.findCorners();
    std::unordered_map<int, int> common = g.bfs(corners[0]);

    for (auto n : corners | std::views::drop(1)) {
        auto c = g.bfs(n);
        for (auto& [k, v] : c) {
            if (common.contains(k) and common[k] != v)
                common.erase(k);
        }
    }

    std::println("{}", common);

    int A = corners[0];
    auto cA = g.bfs(A);

    int len = INT_MAX;
    int B;

    for (auto c : corners | std::views::drop(1))
        if (cA[c] < len) {
            B = c;
            len = cA[c];
        }

    auto cB = g.bfs(B);

    auto pos = [&](int n) -> Coord {
        return {(cA[n] - cB[n] + len) / 2, (cA[n] + cB[n] - len) / 2};
    };

    auto p1 = pos(1);
    auto p2 = pos(2);
    auto p3 = pos(3);

    constexpr Coord rp1 = {47, 30};
    constexpr Coord rp2 = {29, 59};
    constexpr Coord rp3 = {56, 35};

    auto p26 = pos(2026);

    int d1 = manhattan(p1, p26);
    int d2 = manhattan(p2, p26);
    int d3 = manhattan(p3, p26);

    // Luck based ngl
    for (int x = rp1.first - d1; x <= rp1.first + d1; x++) {
        for (int y = rp1.second - d1; y <= rp1.second + d1; y++) {
            if (manhattan({x, y}, rp1) == d1 and
                manhattan({x, y}, rp2) == d2 and
                manhattan({x, y}, rp3) == d3)
                std::println("{},{}", x, y);
        }
    }
}
