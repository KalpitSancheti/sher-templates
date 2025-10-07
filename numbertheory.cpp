/*****************************************************
 * NUMBER THEORY TEMPLATE (C++14 Version)
 * Includes:
 *  1) Sieve of Eratosthenes
 *  2) Prime list extraction
 *  3) GCD and Extended GCD
 *  4) Fast modular exponentiation
 *  5) Modular inverse (prime modulus & general)
 *  6) Prime factorization
 *  7) Euler Totient (phi) [optional usage]
 *****************************************************/

 #include <bits/stdc++.h>
 using namespace std;
 
 /*****************************************************
  * 1) Sieve of Eratosthenes
  *    - isPrime[n] will be true if n is prime.
  *    - Complexity: O(N log log N)
  *****************************************************/
 vector<bool> buildSieve(int N) {
     // N should be >= 2
     vector<bool> isPrime(N + 1, true);
     isPrime[0] = false; 
     isPrime[1] = false;
     for(int i = 2; i * i <= N; i++) {
         if(isPrime[i]) {
             for(int j = i * i; j <= N; j += i) {
                 isPrime[j] = false;
             }
         }
     }
     return isPrime;
 }
 
 /*****************************************************
  * 2) Get List of Primes from Sieve
  *    - After building the sieve, we can gather
  *      all primes up to N in a vector<int>.
  *****************************************************/
 vector<int> getPrimeList(const vector<bool> &isPrime) {
     vector<int> primes;
     for (int i = 2; i < (int)isPrime.size(); i++) {
         if (isPrime[i]) {
             primes.push_back(i);
         }
     }
     return primes;
 }
 
 /*****************************************************
  * 3) GCD & Extended GCD
  *    - gcd_ll(a, b) returns greatest common divisor
  *    - extended_gcd(a, b) returns {g, x, y} such that
  *      g = gcd(a, b) and a*x + b*y = g
  *****************************************************/
 long long gcd_ll(long long a, long long b) {
     return (b == 0) ? a : gcd_ll(b, a % b);
 }
 
 // Returns a tuple (g, x, y) where g = gcd(a,b) and a*x + b*y = g
 tuple<long long, long long, long long> extended_gcd(long long a, long long b) {
     if (b == 0) {
         // gcd(a, 0) = a, so x = 1, y = 0
         return make_tuple(a, 1LL, 0LL);
     }
     long long g, x1, y1;
     tie(g, x1, y1) = extended_gcd(b, a % b);
     long long x = y1;
     long long y = x1 - (a / b) * y1;
     return make_tuple(g, x, y);
 }
 
 /*****************************************************
  * 4) Modular Exponentiation
  *    - Computes (base^exp) % mod in O(log exp)
  *****************************************************/
 long long mod_exp(long long base, long long exp, long long mod) {
     long long result = 1 % mod;
     base = base % mod;
     while (exp > 0) {
         if (exp & 1) {
             result = (result * base) % mod;
         }
         base = (base * base) % mod;
         exp >>= 1;
     }
     return result;
 }
 
 /*****************************************************
  * 5) Modular Inverse
  *    1) If mod is prime, inverse(a) = a^(mod-2) % mod
  *    2) For non-prime mod, use extended_gcd
  *****************************************************/
 
 // 5.1) Modular inverse when mod is prime (Fermat's little theorem)
 long long mod_inv_prime(long long a, long long p) {
     // Requires p is prime and a not divisible by p
     return mod_exp(a, p - 2, p);
 }
 
 // 5.2) Modular inverse (general) using Extended GCD
 //     Works for any 'm' where gcd(a, m) = 1.
 long long mod_inv_general(long long a, long long m) {
     long long g, x, y;
     tie(g, x, y) = extended_gcd(a, m);
     // gcd(a, m) must be 1 for inverse to exist
     if (g != 1) {
         // No modular inverse if gcd != 1
         return -1; // or throw an exception
     }
     // x might be negative, so take it modulo m
     x = (x % m + m) % m;
     return x;
 }
 
 /*****************************************************
  * 6) Prime Factorization
  *    - Uses a list of primes (up to sqrt(n)) to factor n
  *    - Returns a vector of (prime, exponent)
  *****************************************************/
 vector<pair<long long, int>> prime_factor(long long n, const vector<int> &primes) {
     vector<pair<long long, int>> factors;
     for (int p : primes) {
         if ((long long)p * p > n) break;  // No need to check beyond sqrt(n)
         if (n % p == 0) {
             int count = 0;
             while (n % p == 0) {
                 n /= p;
                 count++;
             }
             factors.push_back({p, count});
         }
     }
     // If n > 1 here, then n is prime
     if (n > 1) {
         factors.push_back({n, 1});
     }
     return factors;
 }
 
 /*****************************************************
  * 7) Euler's Totient Function (phi)
  *    - phi(n) = number of integers <= n that are coprime to n
  *    - If n = p1^a1 * p2^a2 * ... * pk^ak,
  *      phi(n) = n * (1 - 1/p1) * (1 - 1/p2) * ... * (1 - 1/pk)
  *****************************************************/
 long long euler_phi(long long n, const vector<int> &primes) {
     auto factors = prime_factor(n, primes);
     long long result = n;
     for (auto &f : factors) {
         long long p = f.first;
         result -= result / p;
     }
     return result;
 }
 
 /*****************************************************
  * Example Usage (C++14):
  *
  * int main() {
  *     ios::sync_with_stdio(false);
  *     cin.tie(nullptr);
  *
  *     // 1) Build sieve up to some maxN
  *     int maxN = 1000000;
  *     vector<bool> isPrime = buildSieve(maxN);
  *
  *     // 2) Extract prime list
  *     vector<int> primes = getPrimeList(isPrime);
  *
  *     // 3) GCD example
  *     cout << gcd_ll(36, 24) << "\n"; // 12
  *
  *     // 4) Modular exponentiation example
  *     cout << mod_exp(2, 10, 1000) << "\n"; // 24
  *
  *     // 5) Modular inverse (prime modulus)
  *     cout << mod_inv_prime(3, 7) << "\n"; // 5, because 3*5 % 7 = 1
  *
  *     // 6) Prime factorization
  *     long long x = 360;
  *     auto pf = prime_factor(x, primes);
  *     // pf might be {{2, 3}, {3, 2}, {5, 1}}
  *
  *     // 7) Euler's Totient
  *     cout << euler_phi(36, primes) << "\n"; // 12
  *
  *     // 8) Extended GCD usage
  *     long long a = 18, b = 30;
  *     long long g, xx, yy;
  *     tie(g, xx, yy) = extended_gcd(a, b);
  *     // g = 6, and 18*xx + 30*yy = 6
  *     cout << g << " " << xx << " " << yy << "\n";
  *
  *     return 0;
  * }
  *****************************************************/
 