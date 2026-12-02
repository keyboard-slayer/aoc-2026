#include <algorithm>
#include <fstream>
#include <map>
#include <print>
#include <string>
#include <vector>

static int part1(const std::map<int, int> n) {
    std::vector<std::pair<int, int>> v(n.begin(), n.end());
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });

    return v[0].first * v[1].first * v[2].first;
}

static int part2(const std::map<int, int> n) {
    std::vector<std::pair<int, int>> v(n.begin(), n.end());
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) {
        return a.second < b.second;
    });

    return v[0].first * v[1].first * v[2].first;
}

int main([[gnu::unused]] int argc, const char* argv[]) {
    std::ifstream f(argv[1]);
    if (!f.is_open())
        std::abort();

    std::string l;
    std::map<int, int> n;

    while (std::getline(f, l)) {
        int nbr = std::stoi(l);
        if (auto idx = n.find(nbr); idx == n.end())
            n[nbr] = 1;
        else
            n[nbr] += 1;
    }

    std::println("Part1: {}\nPart2: {}", part1(n), part2(n));
}
