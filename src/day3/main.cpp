#include <fstream>
#include <optional>
#include <print>

using Cord = std::pair<std::size_t, std::size_t>;

static constexpr Cord toCord(std::size_t cord, std::size_t len) {
    return {cord % len, cord / len};
}

static constexpr std::size_t fromCord(Cord cord, std::size_t len) {
    return cord.second * len + cord.first;
}

static bool hasTree(std::ifstream& f, Cord pos, std::size_t len, std::optional<std::size_t> backup = std::nullopt) {
    if (!backup.has_value())
        backup = f.tellg();

    bool ret = false;
    f.seekg(fromCord(pos, len));
    if (f.peek() == '#') {
        ret = true;
    } else {
        f.clear();
        f.seekg(backup.value());
    }

    return ret;
}

static int findSquare2(std::ifstream& f, std::size_t len, std::size_t rows) {
    auto p1 = toCord(f.tellg() - 1L, len);
    std::size_t backup = f.tellg();
    int ret = 0;

    std::size_t x = p1.first;
    std::size_t y = p1.second;

    for (std::size_t dy = 1; dy <= x && y + dy + 1 < rows; dy++) {
        for (std::size_t dx = 1; x + dx < len - 1 && y + dy + dx < rows; dx++) {
            Cord p2 = {x + dx, y + dy};
            Cord p3 = {x - dy, y + dx};
            Cord p4 = {x + dx - dy, y + dy + dx};

            if (!hasTree(f, p2, len, backup))
                continue;
            if (!hasTree(f, p3, len, backup))
                continue;
            if (!hasTree(f, p4, len, backup))
                continue;

            ret++;
        }
    }

    f.clear();
    f.seekg(fromCord(p1, len) + 1);
    return ret;
}

static int findSquare(std::ifstream& f, std::size_t len) {
    auto p1 = toCord(f.tellg() - 1L, len);
    int ret = 0;

    for (char c = f.get(); c != '\n'; c = f.get()) {
        std::size_t backup = f.tellg();

        if (c == '#') {
            auto p2 = toCord(f.tellg() - 1L, len);
            int d = p2.first - p1.first;

            if (p1.second + d >= len or p2.second + d >= len) {
                continue;
            }

            if (!hasTree(f, {p1.first, p1.second + d}, len, backup))
                continue;

            if (!hasTree(f, {p2.first, p2.second + d}, len, backup))
                continue;

            f.clear();
            f.seekg(backup);
            ret++;
        }
    }

    f.clear();
    f.seekg(fromCord(p1, len) + 1);
    return ret;
}

int main([[gnu::unused]] int argc, const char* argv[]) {
    std::ifstream f(argv[1]);
    if (!f.is_open())
        std::abort();

    std::size_t length = 0;
    int solus1 = 0;
    int solus2 = 0;

    for (char c = f.get(); c != EOF; c = f.get()) {
        if (c == '\n') {
            length = f.tellg();
            f.clear();
            f.seekg(0);
            break;
        }
    }

    for (char c = f.get(); c != EOF; c = f.get()) {
        if (c == '#') {
            solus1 += findSquare(f, length);
        }
    }

    std::println("{}", solus1);

    std::size_t rows = f.tellg();
    f.clear();
    f.seekg(0);

    for (char c = f.get(); c != EOF; c = f.get()) {
        if (c == '#') {
            solus2 += findSquare2(f, length, rows);
        }
    }
    std::println("{}", solus1 + solus2);
}
