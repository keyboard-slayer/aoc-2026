import std;

static std::string getValue(std::ifstream& f) {
    std::string line;
    std::getline(f, line);
    auto pos = line.find(": ");
    return std::string(std::string_view(line).substr(pos + 2));
}

std::string step(std::string seed, std::size_t limit, int i = 0) {
    std::string_view sub = std::string_view(seed).substr(i, i + 1);
    seed.append(sub.rbegin(), sub.rend());

    if (seed.length() >= limit)
        return seed;

    return step(seed, limit, i + 1);
}

std::size_t source(std::string seed, std::size_t r) {
    std::size_t n = std::ceil((-1 + std::sqrt(1 + 8 * (r - seed.length()))) / 2);
    std::size_t ret = n * (n + 3) / 2 + seed.length() - r;
    if (ret > seed.length())
        return source(seed, ret);

    return ret - 1;
}

int main(int, const char* argv[]) {
    std::ifstream f(argv[1]);
    if (not f.is_open())
        std::abort();

    std::string seed = getValue(f);
    std::size_t start = std::stoi(getValue(f));
    std::size_t length = std::stoi(getValue(f));

    std::string pwd = step(seed, length + start);
    auto p = std::string_view(pwd).substr(start - 1, length);
    std::println("{}", p);

    start += 100000000000000;

    for (std::size_t i = 0; i < length; i++) {
        std::print("{}", seed[source(seed, start + i)]);
    }

    std::println();

    // std::string pwd2 = step(seed, length + start);
}
