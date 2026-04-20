#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <cmath>
#include <sstream>
#include <algorithm>

using namespace std;

// ─── Core Algorithms ───────────────────────────────────────────────

bool isPrime(long long n) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (long long i = 3; i <= (long long)sqrt((double)n); i += 2)
        if (n % i == 0) return false;
    return true;
}

vector<long long> getFactors(long long n) {
    vector<long long> factors;
    for (long long i = 1; i <= (long long)sqrt((double)n); i++) {
        if (n % i == 0) {
            factors.push_back(i);
            if (i != n / i) factors.push_back(n / i);
        }
    }
    sort(factors.begin(), factors.end());
    return factors;
}

map<long long, int> primeFactorization(long long n) {
    map<long long, int> factors;
    for (long long p = 2; p * p <= n; p++) {
        while (n % p == 0) {
            factors[p]++;
            n /= p;
        }
    }
    if (n > 1) factors[n]++;
    return factors;
}

vector<long long> sieveOfEratosthenes(long long limit) {
    vector<bool> is_prime(limit + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (long long i = 2; i * i <= limit; i++)
        if (is_prime[i])
            for (long long j = i * i; j <= limit; j += i)
                is_prime[j] = false;
    vector<long long> primes;
    for (long long i = 2; i <= limit; i++)
        if (is_prime[i]) primes.push_back(i);
    return primes;
}

long long largestPrimeFactor(long long n) {
    long long largest = -1;
    for (long long p = 2; p * p <= n; p++) {
        while (n % p == 0) {
            largest = p;
            n /= p;
        }
    }
    if (n > 1) largest = n;
    return largest;
}

bool isPerfect(long long n) {
    if (n < 2) return false;
    long long sum = 1;
    for (long long i = 2; i <= (long long)sqrt((double)n); i++) {
        if (n % i == 0) {
            sum += i;
            if (i != n / i) sum += n / i;
        }
    }
    return sum == n;
}

bool isAbundant(long long n) {
    if (n < 2) return false;
    long long sum = 1;
    for (long long i = 2; i <= (long long)sqrt((double)n); i++) {
        if (n % i == 0) {
            sum += i;
            if (i != n / i) sum += n / i;
        }
    }
    return sum > n;
}

long long eulerTotient(long long n) {
    long long result = n;
    for (long long p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            while (n % p == 0) n /= p;
            result -= result / p;
        }
    }
    if (n > 1) result -= result / n;
    return result;
}

// ─── Output Helpers ────────────────────────────────────────────────

string joinVector(const vector<long long>& v, const string& sep) {
    ostringstream oss;
    for (size_t i = 0; i < v.size(); i++) {
        if (i) oss << sep;
        oss << v[i];
    }
    return oss.str();
}

string factorizationString(const map<long long, int>& m) {
    ostringstream oss;
    bool first = true;
    for (auto& [p, e] : m) {
        if (!first) oss << " x ";
        oss << p;
        if (e > 1) oss << "^" << e;
        first = false;
    }
    return oss.str();
}

// ─── Commands ──────────────────────────────────────────────────────

void cmdAnalyze(long long n) {
    cout << "NUMBER:" << n << "\n";
    cout << "IS_PRIME:" << (isPrime(n) ? "yes" : "no") << "\n";

    auto factors = getFactors(n);
    cout << "FACTOR_COUNT:" << factors.size() << "\n";
    cout << "FACTORS:" << joinVector(factors, ",") << "\n";

    auto pf = primeFactorization(n);
    cout << "PRIME_FACTORIZATION:" << factorizationString(pf) << "\n";

    cout << "LARGEST_PRIME_FACTOR:" << largestPrimeFactor(n) << "\n";
    cout << "IS_PERFECT:" << (isPerfect(n) ? "yes" : "no") << "\n";
    cout << "IS_ABUNDANT:" << (isAbundant(n) ? "yes" : "no") << "\n";
    cout << "EULER_TOTIENT:" << eulerTotient(n) << "\n";
}

void cmdRange(long long lo, long long hi) {
    auto primes = sieveOfEratosthenes(hi);
    vector<long long> inRange;
    for (auto p : primes)
        if (p >= lo) inRange.push_back(p);

    cout << "RANGE:" << lo << "-" << hi << "\n";
    cout << "COUNT:" << inRange.size() << "\n";
    cout << "PRIMES:" << joinVector(inRange, ",") << "\n";
}

void cmdFactors(long long n) {
    auto factors = getFactors(n);
    cout << "NUMBER:" << n << "\n";
    cout << "FACTOR_COUNT:" << factors.size() << "\n";
    cout << "FACTORS:" << joinVector(factors, ",") << "\n";
}

void cmdFactorize(long long n) {
    auto pf = primeFactorization(n);
    cout << "NUMBER:" << n << "\n";
    cout << "PRIME_FACTORIZATION:" << factorizationString(pf) << "\n";
    cout << "LARGEST_PRIME_FACTOR:" << largestPrimeFactor(n) << "\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "ERROR:No command given\n";
        return 1;
    }

    string cmd = argv[1];

    if (cmd == "analyze" && argc == 3) {
        long long n = stoll(argv[2]);
        cmdAnalyze(n);
    } else if (cmd == "range" && argc == 4) {
        long long lo = stoll(argv[2]), hi = stoll(argv[3]);
        cmdRange(lo, hi);
    } else if (cmd == "factors" && argc == 3) {
        long long n = stoll(argv[2]);
        cmdFactors(n);
    } else if (cmd == "factorize" && argc == 3) {
        long long n = stoll(argv[2]);
        cmdFactorize(n);
    } else {
        cout << "ERROR:Unknown command\n";
        return 1;
    }

    return 0;
}
