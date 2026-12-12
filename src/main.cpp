// main.cpp - CLI cua do an Combinatorial Generation
//   combgen comb N K [--first M]     in M to hop dau tien (mac dinh 20)
//   combgen subset N [--first M]     in M tap con dau tien theo ma Gray
//   combgen perm N [--first M]       in M hoan vi dau tien
//   combgen cost comb N K | cost subset N | cost perm N
//                                     sinh het, in chi phi trung binh / lon nhat tren moi phan tu
//   combgen verify                   chay bo kiem tra tu dong
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include "combgen.hpp"
#include "verify.hpp"

using namespace combgen;

static void print_vec(const std::vector<int>& v) {
    std::cout << "{";
    for (size_t i = 0; i < v.size(); ++i) std::cout << (i ? ", " : "") << v[i];
    std::cout << "}";
}

static void print_mask(std::uint64_t m, int n) {
    std::cout << "{";
    bool first = true;
    for (int i = 0; i < n; ++i)
        if (m >> i & 1ULL) {
            std::cout << (first ? "" : ", ") << i;
            first = false;
        }
    std::cout << "}  bit=";
    for (int i = n - 1; i >= 0; --i) std::cout << (m >> i & 1ULL);
}

static void usage() {
    std::cout << "Cach dung:\n"
                 "  combgen comb N K [--first M]\n"
                 "  combgen subset N [--first M]\n"
                 "  combgen perm N [--first M]\n"
                 "  combgen cost comb N K | cost subset N | cost perm N\n"
                 "  combgen verify\n";
}

// Sinh het, do chi phi: tong, trung binh, lon nhat tren mot phan tu (don vi: phep toan dem duoc).
template <class Gen>
static void run_cost(Gen& g) {
    using clock = std::chrono::steady_clock;
    std::uint64_t max_cost = 0, last = 0;
    auto t0 = clock::now();
    while (g.next()) {
        const Stats& s = g.stats();
        std::uint64_t total = s.steps + s.swaps;
        if (total - last > max_cost) max_cost = total - last;
        last = total;
    }
    auto t1 = clock::now();
    double ns = std::chrono::duration<double, std::nano>(t1 - t0).count();
    const Stats& s = g.stats();
    double items = static_cast<double>(s.items);
    std::cout << "so phan tu           : " << s.items << "\n"
              << "tong steps / swaps   : " << s.steps << " / " << s.swaps << "\n"
              << "trung binh/phan tu   : " << (items ? (s.steps + s.swaps) / items : 0.0) << " phep toan\n"
              << "lon nhat 1 phan tu   : " << max_cost << " phep toan\n"
              << "thoi gian/phan tu    : " << (items ? ns / items : 0.0) << " ns (so bo, da gom vong lap do)\n";
}

int main(int argc, char** argv) {
    std::vector<std::string> args(argv + 1, argv + argc);
    if (args.empty()) {
        usage();
        return 1;
    }
    long long first = 20;
    for (size_t i = 0; i + 1 < args.size(); ++i)
        if (args[i] == "--first") {
            first = std::atoll(args[i + 1].c_str());
            args.erase(args.begin() + i, args.begin() + i + 2);
            break;
        }

    const std::string& cmd = args[0];
    if (cmd == "verify") {
        bool ok = verify_all();
        std::cout << (ok ? "TAT CA DAT\n" : "CO LOI\n");
        return ok ? 0 : 1;
    }
    if (cmd == "comb" && args.size() == 3) {
        LexCombinations g(std::atoi(args[1].c_str()), std::atoi(args[2].c_str()));
        for (long long i = 0; i < first && g.next(); ++i) {
            print_vec(g.current());
            std::cout << "\n";
        }
        return 0;
    }
    if (cmd == "subset" && args.size() == 2) {
        int n = std::atoi(args[1].c_str());
        GraySubsets g(n);
        for (long long i = 0; i < first && g.next(); ++i) {
            print_mask(g.current(), n);
            std::cout << "\n";
        }
        return 0;
    }
    if (cmd == "perm" && args.size() == 2) {
        Permutations g(std::atoi(args[1].c_str()));
        for (long long i = 0; i < first && g.next(); ++i) {
            print_vec(g.current());
            std::cout << "\n";
        }
        return 0;
    }
    if (cmd == "cost" && args.size() >= 3) {
        if (args[1] == "comb" && args.size() == 4) {
            LexCombinations g(std::atoi(args[2].c_str()), std::atoi(args[3].c_str()));
            run_cost(g);
            return 0;
        }
        if (args[1] == "subset" && args.size() == 3) {
            GraySubsets g(std::atoi(args[2].c_str()));
            run_cost(g);
            return 0;
        }
        if (args[1] == "perm" && args.size() == 3) {
            Permutations g(std::atoi(args[2].c_str()));
            run_cost(g);
            return 0;
        }
    }
    usage();
    return 1;
}
