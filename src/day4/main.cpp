import std;

int detectPattern(std::string_view line) {
    for (std::size_t p = 1; p <= line.size(); p++) {
        std::vector<char> pattern(p, '\0');
        bool ok = true;
        for (std::size_t i = 0; i < line.length() && ok; i++) {
            if (line[i] == '?')
                continue;

            if (pattern[i % p] == '\0')
                pattern[i % p] = line[i];

            ok = pattern[i % p] == line[i];
        }

        if (ok)
            return p;
    }

    return 0;
}

int main([[gnu::unused]] int argc, const char* argv[]) {
    std::ifstream f(argv[1]);
    if (!f.is_open())
        std::abort();

    std::string l;
    std::string part2;
    int sum = 0;

    while (std::getline(f, l)) {
        sum += detectPattern(l);
        part2 += l;
    }

    std::println("{}", sum);
    std::println("{}", detectPattern(part2));

    return 0;
}
