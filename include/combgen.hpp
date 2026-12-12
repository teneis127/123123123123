// combgen.hpp - Ba bo sinh to hop: to hop, tap con, hoan vi
// Do an DSA - Combinatorial Generation (tham khao: TAOCP Vol. 4A, muc 7.2.1)
// Bien dich voi C++20 (can <bit>).
#pragma once
#include <algorithm>
#include <bit>
#include <cstdint>
#include <numeric>
#include <vector>

namespace combgen {

// Bo dem phep toan: dung de do chi phi moi phan tu (yeu cau 3 cua de tai).
struct Stats {
    std::uint64_t items = 0;  // so phan tu da sinh
    std::uint64_t steps = 0;  // so lan so sanh / gan khi tim vi tri va cap nhat
    std::uint64_t swaps = 0;  // so lan hoan doi (chi dung cho hoan vi)
};

// ---------------------------------------------------------------------------
// 1) To hop chap k cua {0..n-1}, theo thu tu tu dien.
//    Y tuong: tim vi tri phai nhat con tang duoc, tang no len 1,
//    roi dat cac vi tri phia sau thanh day tang lien tiep.
// ---------------------------------------------------------------------------
class LexCombinations {
public:
    LexCombinations(int n, int k) : n_(n), k_(k) { reset(); }

    void reset() {
        stats_ = Stats{};
        started_ = false;
        done_ = (n_ < 0 || k_ < 0 || k_ > n_);
        c_.assign(done_ ? 0 : k_, 0);
        for (int i = 0; i < static_cast<int>(c_.size()); ++i) c_[i] = i;
    }

    // Tra ve true neu sinh duoc phan tu moi (xem bang current()), false neu het.
    bool next() {
        if (done_) return false;
        if (!started_) {
            started_ = true;
            ++stats_.items;
            return true;
        }
        int i = k_ - 1;
        while (i >= 0 && c_[i] == n_ - k_ + i) {  // vi tri da dat toi da
            --i;
            ++stats_.steps;
        }
        if (i < 0) {
            done_ = true;
            return false;
        }
        ++c_[i];
        ++stats_.steps;
        for (int j = i + 1; j < k_; ++j) {
            c_[j] = c_[j - 1] + 1;
            ++stats_.steps;
        }
        ++stats_.items;
        return true;
    }

    const std::vector<int>& current() const { return c_; }
    const Stats& stats() const { return stats_; }

private:
    int n_, k_;
    bool started_ = false, done_ = false;
    std::vector<int> c_;
    Stats stats_;
};

// ---------------------------------------------------------------------------
// 2) Tat ca tap con cua {0..n-1} theo ma Gray (hai tap lien tiep khac nhau 1 phan tu).
//    Y tuong: phan tu thu i la i ^ (i >> 1); buoc tu i-1 sang i chi dao bit thap nhat
//    bang 1 cua i. Moi tap con duoc bieu dien bang mat na bit (n <= 62).
// ---------------------------------------------------------------------------
class GraySubsets {
public:
    explicit GraySubsets(int n) : n_(n) { reset(); }

    void reset() {
        stats_ = Stats{};
        started_ = false;
        done_ = false;
        idx_ = 0;
        mask_ = 0;
        flipped_ = -1;
        total_ = (n_ >= 0 && n_ <= 62) ? (1ULL << n_) : 0;
        if (total_ == 0) done_ = true;
    }

    bool next() {
        if (done_) return false;
        if (!started_) {
            started_ = true;
            ++stats_.items;
            return true;
        }
        ++idx_;
        if (idx_ >= total_) {
            done_ = true;
            return false;
        }
        flipped_ = std::countr_zero(idx_);  // bit can dao
        mask_ ^= (1ULL << flipped_);
        ++stats_.steps;
        ++stats_.items;
        return true;
    }

    std::uint64_t current() const { return mask_; }
    int flipped_bit() const { return flipped_; }  // -1 o phan tu dau tien
    const Stats& stats() const { return stats_; }

private:
    int n_;
    bool started_ = false, done_ = false;
    std::uint64_t idx_ = 0, mask_ = 0, total_ = 0;
    int flipped_ = -1;
    Stats stats_;
};

// ---------------------------------------------------------------------------
// 3) Hoan vi theo thu tu tu dien - Algorithm L (Knuth, TAOCP 7.2.1.2).
//    Y tuong: (1) tim j lon nhat sao cho a[j] < a[j+1]; (2) tim l lon nhat sao cho
//    a[j] < a[l]; (3) doi cho a[j], a[l]; (4) dao doan a[j+1..n-1].
//    Neu day co phan tu trung thi sinh ra cac hoan vi da tap (khong lap).
// ---------------------------------------------------------------------------
class Permutations {
public:
    explicit Permutations(int n) {
        first_.assign(n < 0 ? 0 : n, 0);
        std::iota(first_.begin(), first_.end(), 0);
        reset();
    }
    // Truyen vao day gia tri bat ky (se duoc sap tang dan de lam hoan vi dau tien).
    explicit Permutations(std::vector<int> values) : first_(std::move(values)) {
        std::sort(first_.begin(), first_.end());
        reset();
    }

    void reset() {
        a_ = first_;
        stats_ = Stats{};
        started_ = false;
        done_ = false;
    }

    bool next() {
        if (done_) return false;
        if (!started_) {
            started_ = true;
            ++stats_.items;
            return true;
        }
        const int n = static_cast<int>(a_.size());
        int j = n - 2;
        while (j >= 0 && a_[j] >= a_[j + 1]) {
            --j;
            ++stats_.steps;
        }
        if (j < 0) {
            done_ = true;
            return false;
        }
        int l = n - 1;
        while (a_[j] >= a_[l]) {
            --l;
            ++stats_.steps;
        }
        std::swap(a_[j], a_[l]);
        ++stats_.swaps;
        for (int lo = j + 1, hi = n - 1; lo < hi; ++lo, --hi) {
            std::swap(a_[lo], a_[hi]);
            ++stats_.swaps;
        }
        ++stats_.items;
        return true;
    }

    const std::vector<int>& current() const { return a_; }
    const Stats& stats() const { return stats_; }

private:
    std::vector<int> first_, a_;
    bool started_ = false, done_ = false;
    Stats stats_;
};

}  // namespace combgen
