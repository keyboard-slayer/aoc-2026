#include <z3++.h>

import std;

using Coord = std::pair<int, int>;
using Mapping = std::map<std::string, Coord>;
using Wait = std::map<std::string, std::set<std::string>>;
using Def = std::map<std::string, std::vector<std::string>>;

static const std::regex simple(R"(^(\w+) is at ([+-]?\d+),([+-]?\d+)$)");
static const std::regex rel(R"(^(\w+) is ([+-]?\d+),([+-]?\d+) from (\w+)$)");
static const std::regex bet(R"(^(\w+) is between (\w+) and (\w+)$)");

void eval(std::string l, Mapping& m, Wait& w) {
    std::smatch r;
    std::string k;
    std::string n;

    if (std::regex_search(l, r, simple)) {
        n = r[1].str();
        k = n;

        m[k] = {std::stoi(r[2].str()), std::stoi(r[3].str())};
    } else if (std::regex_search(l, r, rel)) {
        n = r[1].str();
        auto key = r[4].str();
        if (not m.contains(key)) {
            if (w.contains(key))
                w[key].insert(l);
            else
                w[key] = {l};
        } else {
            k = n;
            auto other = m[key];
            m[k] = {std::stoi(r[2].str()) + other.first, std::stoi(r[3].str()) + other.second};
        }
    } else if (std::regex_search(l, r, bet)) {
        n = r[1].str();
        auto k1 = r[2].str();
        auto k2 = r[3].str();

        if (not m.contains(k1)) {
            if (w.contains(k1))
                w[k1].insert(l);
            else
                w[k1] = {l};
        } else if (not m.contains(k2)) {
            if (w.contains(k2))
                w[k2].insert(l);
            else
                w[k2] = {l};
        } else {
            k = n;
            auto o1 = m[k1];
            auto o2 = m[k2];
            m[k] = {(o1.first + o2.first) / 2, (o1.second + o2.second) / 2};
        }
    }

    if (not k.empty() and w.contains(k)) {
        for (auto l : w[k]) {
            eval(l, m, w);
        }

        w.erase(k);
    }
}

std::pair<z3::expr, z3::expr> coord(z3::context& ctx, const std::string& name) {
    return {
        ctx.real_const((name + "_x").c_str()),
        ctx.real_const((name + "_y").c_str())
    };
}

void eval2(const std::string& l, z3::solver& s, z3::context& ctx) {
    std::smatch r;

    if (std::regex_match(l, r, simple)) {
        auto a = coord(ctx, r[1].str());
        s.add(a.first == ctx.real_val(r[2].str().c_str()));
        s.add(a.second == ctx.real_val(r[3].str().c_str()));
    } else if (std::regex_match(l, r, rel)) {
        auto a = coord(ctx, r[1].str());
        auto b = coord(ctx, r[4].str());
        s.add(a.first == b.first + ctx.real_val(r[2].str().c_str()));
        s.add(a.second == b.second + ctx.real_val(r[3].str().c_str()));
    } else if (std::regex_match(l, r, bet)) {
        auto a = coord(ctx, r[1].str());
        auto b = coord(ctx, r[2].str());
        auto c = coord(ctx, r[3].str());
        s.add(2 * a.first == b.first + c.first);
        s.add(2 * a.second == b.second + c.second);
    }
}

int main(int, char* argv[]) {
    std::ifstream f(argv[1]);
    if (not f.is_open())
        std::abort();

    std::string l;

    Def d;
    Mapping m;
    Wait w;

    z3::context ctx;
    z3::solver solver(ctx);

    while (!f.eof()) {
        std::getline(f, l);
        eval(l, m, w);
        eval2(l, solver, ctx);
    }

    std::println("{}", m["SHOVEL"]);

    solver.check();

    auto x = coord(ctx, "X");
    auto model = solver.get_model();

    std::println("{},{}", model.eval(x.first, true).get_numeral_int64(), model.eval(x.second, true).get_numeral_int64());
}
