#include "RandomStreamGen.h"

#include <cmath>

RandomStreamGen::RandomStreamGen(std::uint32_t seed)
        : rng_(seed),
          alphabet_("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz-"),
          len_dist_(1, 30),
          ch_dist_(0, static_cast<int>(alphabet_.size()) - 1) {}

void RandomStreamGen::generate(std::size_t N) {
    stream_.clear();
    stream_.reserve(N);
    for (std::size_t i = 0; i < N; ++i) {
        stream_.push_back(genOne_());
    }
}

const std::vector<std::string>& RandomStreamGen::stream() const {
    return stream_;
}

std::vector<std::size_t> RandomStreamGen::splitPointsByStep(int step_percent) const {
    std::vector<std::size_t> points;
    if (stream_.empty()) return points;
    if (step_percent <= 0) step_percent = 10;

    for (int p = step_percent; p <= 100; p += step_percent) {
        double frac = static_cast<double>(p) / 100.0;
        std::size_t cnt = static_cast<std::size_t>(std::floor(frac * stream_.size()));
        points.push_back(cnt);
    }
    if (points.empty() || points.back() != stream_.size()) {
        points.push_back(stream_.size());
    }
    return points;
}

std::string RandomStreamGen::genOne_() {
    int len = len_dist_(rng_);
    std::string s;
    s.reserve(len);
    for (int i = 0; i < len; ++i) {
        s.push_back(alphabet_[ch_dist_(rng_)]);
    }
    return s;
}
