#include "HyperLogLog.h"

#include <cmath>

HyperLogLog::HyperLogLog(int B) : B_(B) {
    if (B_ < 1) B_ = 1;
    if (B_ > 31) B_ = 31; // чтобы не стало 0
    std::size_t q = (std::size_t)1 << B_;
    rank_.assign(q, 0);
}

int HyperLogLog::clz32_(std::uint32_t x) {
    if (x == 0) return 32;
    int cnt = 0;
    for (int bit = 31; bit >= 0; --bit) {
        if ((x >> bit) & 1u) break;
        cnt++;
    }
    return cnt;
}

double HyperLogLog::alpha_(std::size_t q) {
    if (q == 16) return 0.673;
    if (q == 32) return 0.697;
    if (q == 64) return 0.709;
    return 0.7213 / (1.0 + 1.079 / (double)q);
}

void HyperLogLog::add(std::uint32_t x) {
    std::uint32_t j = x >> (32 - B_);
    std::uint32_t w = x << B_;

    int rho = clz32_(w) + 1;
    int max_rho = (32 - B_) + 1;
    if (rho > max_rho) rho = max_rho;

    if (rho > (int)rank_[j]) rank_[j] = (std::uint8_t)rho;
}

double HyperLogLog::estimate() const {
    std::size_t q = rank_.size();
    double sum = 0.0;

    for (std::size_t j = 0; j < q; ++j) {
        sum += std::pow(2.0, -(double)rank_[j]);
    }

    double a = alpha_(q);
    double E = a * (double)q * (double)q / sum;
    return E;
}
