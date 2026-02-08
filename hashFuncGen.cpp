#include "HashFuncGen.h"

HashFuncGen::HashFuncGen(std::uint32_t seed)
        : seed_(seed) {}

std::uint32_t HashFuncGen::fnv1a32_(const std::string& s) noexcept {
    std::uint32_t h = 2166136261u;
    for (unsigned char c : s) {
        h ^= static_cast<std::uint32_t>(c);
        h *= 16777619u;
    }
    return h;
}

std::uint32_t HashFuncGen::mix32_(std::uint32_t x) noexcept {
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
}

std::uint32_t HashFuncGen::operator()(const std::string& s) const noexcept {
    std::uint32_t h = fnv1a32_(s);
    h ^= seed_;
    h += 0x9e3779b9u;
    return mix32_(h);
}
