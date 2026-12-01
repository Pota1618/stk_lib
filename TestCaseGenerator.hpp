#include <random>
#include <cassert>
#include <iostream>

class RandomNumberGenerator {
protected:
	using i64 = long long;
	using ui64 = unsigned long long;
	ui64 seed;
	std::mt19937_64 mt;
public:
	RandomNumberGenerator() : seed(123), mt(seed) {}
	RandomNumberGenerator(i64 random_seed) : seed(random_seed), mt(seed) {}

	i64 uniform() { return mt(); }
	// [0, n)
	i64 uniform(i64 n) { 
		assert(n > 0);
		return mt() % n; 
	}
	// [l, r)
	i64 uniform(i64 l, i64 r) {
		assert(l < r);
		return l + uniform(r-l);
	}
	// includes empty range
	std::pair<i64, i64> range(i64 n) {
		assert(n > 0);
		i64 res_l = uniform(n);
		i64 res_r = res_l + uniform(n - res_l + 1);
		return std::make_pair(res_l, res_r);
	}
	// includes empty range
	std::pair<i64, i64> range(i64 l, i64 r) {
		assert(l < r);
		auto [res_l, res_r] = range(r - l);
		return std::make_pair(l + res_l, l + res_r);
	}
	// ( [0,n), [0,n) )
	std::pair<i64, i64> point(i64 n) {
		assert(n > 0);
		return std::make_pair(uniform(n), uniform(n));
	}
	std::pair<i64, i64> point(i64 n, i64 m) {
		assert(n > 0 && m > 0);
		return std::make_pair(uniform(n), uniform(m));
	}
	std::pair<i64, i64> point(i64 n_min, i64 n_max, i64 m_min, i64 m_max) {
		assert(n_min < n_max && m_min < m_max);
		return std::make_pair(uniform(n_min, n_max), uniform(m_min, m_max));
	}
};

class TestCaseGenerator {
private:
	RandomNumberGenerator rng;
	using i64 = long long;
	using ui64 = unsigned long long;
public:
	TestCaseGenerator(i64 seed) : rng(seed) {}
	
	void int_sequence(i64 n, i64 mn, i64 mx) {
		std::cout << n << '\n';
		for(i64 i = 0; i < n; ++i) {
			std::cout << rng.uniform(mn, mx) << (i == n - 1 ? '\n' : ' ');
		}
	}
	
	void int_ranges(i64 n, i64 mn, i64 mx) {
		std::cout << n << '\n';
		for(i64 i = 0; i < n; ++i) {
			auto [l, r] = rng.range(mn, mx);
			std::cout << l << r << (i == n - 1 ? '\n' : ' ');
		}
	}
};
