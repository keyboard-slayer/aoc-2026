import std;
using std::operator""sv;

struct Operator {
    std::string dbg;
    std::function<int(int)> apply;

    int operator()(int n) {
        return apply(n);
    }

    Operator(std::string_view sv) : dbg(sv) {
        std::string op(sv);

        if (auto pos = op.find("->"); pos != std::string::npos) {
            std::string_view lhs = std::string_view(op).substr(0, pos);
            std::string_view rhs = std::string_view(op).substr(pos + 2);

            apply = [lhs = std::string(lhs), rhs = std::string(rhs)](int n) {
                std::string s = std::to_string(n);

                for (auto pos = s.find(lhs); pos != std::string::npos; pos = s.find(lhs, pos + rhs.size()))
                    s.replace(pos, lhs.size(), rhs);

                return std::stoi(s);
            };
        } else if (std::isdigit(op[0])) {
            apply = [op](int n) {
                if (n == 0)
                    return std::stoi(op.c_str());
                else
                    return n * 10 + std::stoi(op.c_str());
            };
        } else if (op[0] == '*') {
            op.erase(0, 1);
            apply = [op](int n) {
                return std::stoi(op.c_str()) * n;
            };
        } else if (op[0] == '/') {
            op.erase(0, 1);
            apply = [op](int n) {
                return n / std::stoi(op.c_str());
            };
        } else if (op == "oct") {
            apply = [](int n) {
                return std::stoi(std::format("{:o}", n));
            };
        } else if (op == "bksp") {
            apply = [](int n) {
                return n / 10;
            };
        }
    };
};

int main(int, const char* argv[]) {
    std::ifstream f(argv[1]);
    if (!f.is_open())
        std::abort();

    std::string btns;
    f.get();

    std::getline(f, btns);
    btns.pop_back();

    std::vector<Operator> ops;
    std::set<int> numbers = {0};

    for (const auto w : std::views::split(btns, "] ["sv)) {
        Operator op = std::string_view(w);
        ops.push_back(op);
    }

    for (int i = 0; i < 3; i++) {
        std::vector<int> run = {};
        for (auto op : ops) {
            for (auto n : numbers) {
                run.push_back(op(n));
            }
        }
        numbers.insert(run.begin(), run.end());
    }

    std::println("{}", std::accumulate(numbers.begin(), numbers.end(), 0));

    // Part 2
    numbers.clear();
    numbers.insert(0);

    for (;;) {
        std::vector<int> run = {};
        for (auto op : ops) {
            for (auto n : numbers) {
                auto ret = op(n);
                if (ret < 1e4 and not numbers.contains(ret))
                    run.push_back(op(n));
            }
        }
        if (run.size() == 0)
            break;

        numbers.insert(run.begin(), run.end());
    }

    std::println("{}", std::accumulate(numbers.begin(), numbers.end(), 0));

    return 0;
}
