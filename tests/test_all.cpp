// test_all.cpp - Kiem thu tu dong (khong dung thu vien ngoai)
// Gom: (1) vi du nho da hand-trace, (2) edge case, (3) kiem tra quy mo lon.
#include <iostream>
#include <vector>

#include "combgen.hpp"
#include "verify.hpp"

using namespace combgen;

static int g_fail = 0, g_total = 0;
#define CHECK(cond, name)                                         \
    do {                                                          \
        ++g_total;                                                \
        if (cond) {                                               \
            std::cout << "[PASS] " << name << "\n";               \
        } else {                                                  \
            ++g_fail;                                             \
            std::cout << "[FAIL] " << name << "\n";               \
        }                                                         \
    } while (0)

template <class Gen>
static std::vector<std::vector<int>> collect_vec(Gen g) {
    std::vector<std::vector<int>> out;
    while (g.next()) out.push_back(g.current());
    return out;
}

static std::vector<std::uint64_t> collect_masks(GraySubsets g) {
    std::vector<std::uint64_t> out;
    while (g.next()) out.push_back(g.current());
    return out;
}

int main() {
    // ---- (1) Vi du nho da hand-trace ----
    using V = std::vector<std::vector<int>>;
    CHECK(collect_vec(LexCombinations(4, 2)) == (V{{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}}),
          "hand-trace: C(4,2) theo thu tu tu dien");
    CHECK(collect_masks(GraySubsets(3)) == (std::vector<std::uint64_t>{0, 1, 3, 2, 6, 7, 5, 4}),
          "hand-trace: tap con ma Gray n=3 (mat na bit)");
    CHECK(collect_vec(Permutations(3)) == (V{{0, 1, 2}, {0, 2, 1}, {1, 0, 2}, {1, 2, 0}, {2, 0, 1}, {2, 1, 0}}),
          "hand-trace: hoan vi n=3 (Algorithm L)");

    // ---- (2) Edge case ----
    CHECK(collect_vec(LexCombinations(0, 0)).size() == 1, "edge: C(0,0) co 1 to hop rong");
    CHECK(collect_vec(LexCombinations(5, 0)).size() == 1, "edge: k=0 co 1 to hop rong");
    CHECK(collect_vec(LexCombinations(5, 5)).size() == 1, "edge: k=n co 1 to hop");
    CHECK(collect_vec(LexCombinations(3, 5)).empty(), "edge: k>n khong co to hop");
    CHECK(collect_masks(GraySubsets(0)).size() == 1, "edge: n=0 co 1 tap con (tap rong)");
    CHECK(collect_vec(Permutations(0)).size() == 1, "edge: hoan vi n=0 co 1 phan tu (rong)");
    CHECK(collect_vec(Permutations(1)).size() == 1, "edge: hoan vi n=1 co 1 phan tu");
    CHECK(collect_vec(Permutations(std::vector<int>{7, 7, 7})).size() == 1, "edge: toan phan tu trung -> 1 hoan vi");
    CHECK(collect_vec(Permutations(std::vector<int>{1, 1, 2})).size() == 3, "edge: {1,1,2} co 3 hoan vi da tap");

    // ---- (3) Kiem tra quy mo lon (xem verify.hpp) ----
    std::cout << "\n--- Kiem tra quy mo lon ---\n";
    bool big_ok = verify_all();
    ++g_total;
    if (!big_ok) ++g_fail;

    std::cout << "\nTong ket: " << (g_total - g_fail) << "/" << g_total << " nhom kiem tra dat\n";
    return g_fail == 0 ? 0 : 1;
}
