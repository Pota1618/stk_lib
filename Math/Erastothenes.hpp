#include <vector>
#include <cassert>

class ErastothenesSieve {
private:
	const int max_N;
	std::vector<bool> m_is_prime;
	std::vector<int> m_min_factor;
	std::vector<int> m_mu;
public:
	explicit ErastothenesSieve(const int N) : max_N(N), m_is_prime(N + 1, true), m_min_factor(N + 1, -1), m_mu(N + 1, 1) {
		assert(1 <= N);
		m_is_prime[0] = m_is_prime[1] = false;
		m_min_factor[1] = 1;
		for(int p = 2; p <= N; ++p) if(m_is_prime[p]) {
			m_min_factor[p] = p;
			m_mu[p] = -1;
			
			for(int q = p * 2; q <= N; q += p) {
				m_is_prime[q] = false;
				if(m_min_factor[q] == -1) m_min_factor[q] = p;
				
				if((q / p) % p == 0) m_mu[q] = 0;
				else m_mu[q] = -m_mu[q]; // p で二回以上割れないとき、p は新しい素数なので *= -1
			}
		}
	}
	
	bool is_prime(int x) {
		assert(0 <= x && x <= max_N);
		return m_is_prime[x]; // 定数倍が良さそうなので bool 配列に変更
	}
	
	std::vector<std::pair<int, int>> factor(int x) {
		assert(1 <= x);
		
		if(x <= max_N) {
			std::vector<std::pair<int, int>> res;
			while(x > 1) {
				int p = m_min_factor[x];
				int e = 0;
				while(m_min_factor[x] == p) {
					x /= p;
					++e;
				}
				res.emplace_back(p, e);
			}
			return res;
		}
		else {
			// sqrt(x) <= max_N
			assert(x / max_N <= max_N);
			std::vector<std::pair<int, int>> res;
			for(int p = 2; p <= max_N; ++p) if(is_prime(p)) {
				if(x % p) continue;
				res.emplace_back(p, 0);
				while(x % p == 0) {
					res.back().second += 1;
					x /= p;
				}
			}
			if(x > 1) {
				res.emplace_back(x, 1);
			}
			return res;
		}
	}
	
	/*
	n <= 10^9 の範囲では、約数の個数の最大値は 1344 (n=735134400)
	*/
	std::vector<int> divisors(int n) {
		assert(1 <= n && n <= max_N);
		std::vector<int> res({1});
		auto pf = factor(n);
		for(auto p : pf) {
			int sz = (int)res.size();
			for(int i = 0; i < sz; ++i) {
				int pp = 1;
				for(int e = 1; e <= p.second; ++e) {
					pp *= p.first;
					res.emplace_back(res[i] * pp);
				}
			}
		}
		return res;
	}
	
	/*
	mobius(1) := 1
	mobius(n) := 0 ... ある素数 p で 2 回以上割り切れる
	mobius(n) := (-1)^k ... p1 * p2 * ... * pk と素因数分解できる
	*/
	int mobius(int n) {
		assert(1 <= n);
		if(n <= max_N) {
			return m_mu[n];
		}
		else {
			// sqrt(n) <= max_N
			assert(n / max_N <= max_N);
			auto pf = factor(n);
			for(auto& [p, e] : pf) {
				if(e >= 2) return 0;
			}
			return (pf.size() % 2) ? -1 : 1;
		}
	}
	
	int euler_phi(int n) {
		auto pf = factor(n);
		for(auto& [p, e] : pf) {
			n = n - n / p;
		}
		return n;
	}
};
