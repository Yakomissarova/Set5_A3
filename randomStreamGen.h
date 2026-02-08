#pragma once

#include <string>
#include <vector>
#include <random>
#include <cstddef>
#include <cstdint>

class RandomStreamGen {
public:
    explicit RandomStreamGen(std::uint32_t seed = 1);
    void generate(std::size_t N);
    const std::vector<std::string>& stream() const;
    std::vector<std::size_t> splitPointsByStep(int step_percent) const;

private:
    std::string genOne_();

    std::mt19937 rng_;
    std::string alphabet_;
    std::uniform_int_distribution<int> len_dist_;
    std::uniform_int_distribution<int> ch_dist_;
    std::vector<std::string> stream_;
};
