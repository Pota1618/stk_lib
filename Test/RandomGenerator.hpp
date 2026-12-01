#pragma once
#include <random>
#include <cstdint>
#include <cassert>
#include <utility>

class RandomNumberGenerator {
private:
    std::mt19937_64 rng;
    using i64 = int64_t;
    using u64 = uint64_t;
public:
    RandomNumberGenerator(u64 seed) : rng(seed) {}
    u64 operator()() { return rng(); }
    // [0, mx)
    u64 u64_less_than(u64 mx) { assert(mx > 0); return rng() % mx; }
    // [mn, mx)
    u64 u64_uniform(u64 mn, u64 mx) {
        assert(mn < mx);
        return u64_less_than(mx - mn) + mn;
    }
    // range within [0, mx)
    // choose l and r independently
    std::pair<u64, u64> u64_range(u64 mx) {
        u64 l = u64_less_than(mx + 1);
        u64 r = u64_less_than(mx + 1);
        if(l > r) std::swap(l, r);
        return std::make_pair(l, r);
    }
};
