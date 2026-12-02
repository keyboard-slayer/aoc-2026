#include <algorithm>
#include <fstream>
#include <print>
#include <vector>

static constexpr auto colors = {'r', 'o', 'y', 'g', 'b', 'v'};

static int distance(char c1, char c2) {
    int delta = (std::find(colors.begin(), colors.end(), c2) - colors.begin()) -
                (std::find(colors.begin(), colors.end(), c1) - colors.begin());

    if (delta <= 0)
        return 6 + delta;
    else
        return delta;
}

int solve(auto content) {
    char ptr = 'r';
    int sum = 0;

    for (auto c : content) {
        sum += distance(ptr, c);
        ptr = c;
    }

    return sum;
}

int main([[maybe_unused]] int argc, const char* argv[]) {
    std::fstream f(argv[1]);
    if (!f.is_open())
        std::abort();

    std::string content;
    std::getline(f, content);
    std::println("{}", solve(content));

    char ptr = 'r';
    std::vector<char> newContent;
    while (not content.empty()) {
        std::vector<int> dists(content.length());
        std::transform(content.begin(), content.end(), dists.begin(), [ptr](char c) {
            return distance(ptr, c);
        });

        auto el = std::max_element(dists.begin(), dists.end()) - dists.begin();
        newContent.push_back(content.at(el));
        content.erase(content.begin() + el);
    }

    std::println("{}", solve(newContent));

    return 0;
}
