// verify.hpp - Kiem tra tu dong tinh dung cua tung bo sinh (yeu cau 1 cua de tai)
// Moi ham kiem tra: (a) du so luong theo cong thuc, (b) moi phan tu hop le,
// (c) dung thu tu da neu => suy ra khong trung (thu tu tang nghiem ngat thi khong lap).
#pragma once
#include <iostream>
#include <string>
#include <vector>

#include "combgen.hpp"

namespace combgen {

struct VerifyResult {
    bool ok = true;
    std::string message;
    std::uint64_t count = 0;
};

inline std::uint64_t binom(int n, int k) {
    if (k < 0 || k > n) return 0;
    std::uint64_t r = 1;
    for (int i = 1; i <= k; ++i) r = r * (n - k + i) / i;  // luon chia het
    return r;
}

inline std::uint64_t factorial(int n) {
    std::uint64_t r = 1;
    for (int i = 2; i <= n; ++i) r *= i;
    return r;
}

// To hop: moi phan tu tang nghiem ngat trong [0,n), cac phan tu tang dan theo thu tu tu dien,
// tong so = C(n,k).
inline VerifyResult verify_combinations(int n, int k) {
    VerifyResult res;
    LexCombinations g(n, k);
    std::vector<int> prev;
    bool has_prev = false;
    while (g.next()) {
        const auto& c = g.current();
        for (int i = 0; i < k; ++i) {
            if (c[i] < 0 || c[i] >= n || (i > 0 && c[i] <= c[i - 1])) {
                res.ok = false;
                res.message = "phan tu khong hop le";
                return res;
            }
        }
        if (has_prev && !(prev < c)) {  // so sanh tu dien cua vector
            res.ok = false;
            res.message = "sai thu tu tu dien";
            return res;
        }
        prev = c;
        has_prev = true;
        ++res.count;
    }
    if (res.count != binom(n, k)) {
        res.ok = false;
        res.message = "sai so luong: " + std::to_string(res.count) + " != C(n,k)";
    }
    return res;
}

// Tap con ma Gray: hai tap lien tiep khac nhau dung 1 bit, khong trung, du 2^n tap.
inline VerifyResult verify_gray(int n) {
    VerifyResult res;
    if (n < 0 || n > 26) {
        res.ok = false;
        res.message = "n ngoai khoang kiem tra (0..26)";
        return res;
    }
    GraySubsets g(n);
    std::vector<bool> seen(1ULL << n, false);
    std::uint64_t prev = 0;
    bool has_prev = false;
    while (g.next()) {
        std::uint64_t m = g.current();
        if (m >= (1ULL << n) || seen[m]) {
            res.ok = false;
            res.message = "tap con khong hop le hoac bi trung";
            return res;
        }
        seen[m] = true;
        if (has_prev && std::popcount(prev ^ m) != 1) {
            res.ok = false;
            res.message = "hai tap lien tiep khong khac dung 1 phan tu";
            return res;
        }
        prev = m;
        has_prev = true;
        ++res.count;
    }
    if (res.count != (1ULL << n)) {
        res.ok = false;
        res.message = "sai so luong: " + std::to_string(res.count) + " != 2^n";
    }
    return res;
}

// Hoan vi: moi phan tu la hoan vi cua {0..n-1}, tang nghiem ngat theo thu tu tu dien,
// tong so = n!, dong thoi doi chieu tung buoc voi std::next_permutation.
inline VerifyResult verify_permutations(int n) {
    VerifyResult res;
    Permutations g(n);
    std::vector<int> ref(n);
    std::iota(ref.begin(), ref.end(), 0);
    std::vector<int> prev;
    std::vector<char> seen(n > 0 ? n : 1);
    bool has_prev = false;
    while (g.next()) {
        const auto& a = g.current();
        std::fill(seen.begin(), seen.end(), 0);
        for (int x : a) {
            if (x < 0 || x >= n || seen[x]) {
                res.ok = false;
                res.message = "khong phai hoan vi";
                return res;
            }
            seen[x] = 1;
        }
        if (has_prev) {
            if (!(prev < a)) {
                res.ok = false;
                res.message = "sai thu tu tu dien";
                return res;
            }
            std::next_permutation(ref.begin(), ref.end());
        }
        if (a != ref) {
            res.ok = false;
            res.message = "khac ket qua std::next_permutation";
            return res;
        }
        prev = a;
        has_prev = true;
        ++res.count;
    }
    if (res.count != factorial(n)) {
        res.ok = false;
        res.message = "sai so luong: " + std::to_string(res.count) + " != n!";
    }
    return res;
}

// Chay toan bo bo kiem tra, in ket qua, tra ve true neu tat ca deu dat.
inline bool verify_all(std::ostream& os = std::cout) {
    bool all_ok = true;
    auto report = [&](const std::string& name, const VerifyResult& r) {
        os << (r.ok ? "[PASS] " : "[FAIL] ") << name << "  (" << r.count << " phan tu)";
        if (!r.ok) os << "  -> " << r.message;
        os << "\n";
        all_ok = all_ok && r.ok;
    };
    for (int n = 0; n <= 12; ++n)
        for (int k = 0; k <= n; ++k)
            if (!verify_combinations(n, k).ok) report("to hop n=" + std::to_string(n) + " k=" + std::to_string(k), verify_combinations(n, k));
    report("to hop tat ca n<=12, k<=n (da kiem tra, chi in loi)", VerifyResult{all_ok, "", 0});
    report("to hop C(20,10)", verify_combinations(20, 10));
    report("to hop C(25,12)", verify_combinations(25, 12));
    for (int n = 0; n <= 20; ++n)
        if (!verify_gray(n).ok) report("tap con Gray n=" + std::to_string(n), verify_gray(n));
    report("tap con Gray n=0..20 (chi in loi)", VerifyResult{all_ok, "", 0});
    report("tap con Gray n=24", verify_gray(24));
    for (int n = 0; n <= 9; ++n)
        if (!verify_permutations(n).ok) report("hoan vi n=" + std::to_string(n), verify_permutations(n));
    report("hoan vi n=0..9 (chi in loi)", VerifyResult{all_ok, "", 0});
    report("hoan vi n=10", verify_permutations(10));
    report("hoan vi n=11", verify_permutations(11));
    return all_ok;
}

}  // namespace combgen
