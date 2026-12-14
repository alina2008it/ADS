// Algorithms and Data Structures - Assignment 1: Recursion
// Student ID: 262277  (x = 2277, v = 7)
#include <iostream>
#include <vector>
#include <string>
using namespace std;

long long calls = 0;      // call counter, reset before each run

// ===================== Task 1: digit sum in base b =====================
long long digitSum(unsigned long long n, unsigned long long b) {
    calls++;
    if (n < b) return n;                    // base case: one digit left
    return n % b + digitSum(n / b, b);      // last digit + sum of the rest
}

void task1() {
    long long n, b;
    cout << "Enter n and b: ";
    if (!(cin >> n >> b)) { cout << "Invalid input\n"; return; }
    if (b < 2) { cout << "Base must be at least 2\n"; return; }
    unsigned long long mag = n < 0 ? 0ULL - (unsigned long long)n : (unsigned long long)n;
    calls = 0;
    long long s = digitSum(mag, b);
    cout << s << " (calls: " << calls << ")\n";
}

// ===================== Task 2: maximum of an array =====================
// reads a[lo..hi) in order, recursively; depth is only log n
bool readArray(vector<long long>& a, int lo, int hi) {
    if (hi - lo == 0) return true;
    if (hi - lo == 1) return (bool)(cin >> a[lo]);
    int mid = lo + (hi - lo) / 2;
    return readArray(a, lo, mid) && readArray(a, mid, hi);
}

long long maxOf(const vector<long long>& a, int lo, int hi) {
    calls++;
    if (hi - lo == 1) return a[lo];         // base case: one element
    int mid = lo + (hi - lo) / 2;
    long long left = maxOf(a, lo, mid);
    long long right = maxOf(a, mid, hi);
    return left > right ? left : right;
}

void task2() {
    long long n;
    cout << "Enter n, then n numbers: ";
    if (!(cin >> n)) { cout << "Invalid input\n"; return; }
    if (n <= 0) { cout << "Array is empty, no maximum\n"; return; }
    if (n > 10000000) { cout << "Array is too large\n"; return; }
    vector<long long> a(n);
    if (!readArray(a, 0, (int)n)) { cout << "Not enough numbers / invalid input\n"; return; }
    calls = 0;
    long long mx = maxOf(a, 0, (int)n);
    cout << mx << " (calls: " << calls << ")\n";
}

// ===================== Task 3: a^n mod m =====================
const long long LINEAR_LIMIT = 10000;   // deeper recursion would overflow the stack

long long mulmod(long long x, long long y, long long m) {
    return (long long)((__int128)x * y % m);
}

// a^n = a * a^(n-1)  -> n + 1 calls
long long powLinear(long long a, long long n, long long m) {
    calls++;
    if (n == 0) return 1 % m;
    return mulmod(a, powLinear(a, n - 1, m), m);
}

// a^n = (a^(n/2))^2, times a if n is odd -> about log2(n) + 2 calls
long long powFast(long long a, long long n, long long m) {
    calls++;
    if (n == 0) return 1 % m;
    long long half = powFast(a, n / 2, m);
    long long r = mulmod(half, half, m);
    if (n % 2 == 1) r = mulmod(r, a, m);
    return r;
}

void task3() {
    long long a, n, m;
    cout << "Enter a, n, m: ";
    if (!(cin >> a >> n >> m)) { cout << "Invalid input\n"; return; }
    if (m <= 0) { cout << "m must be positive\n"; return; }
    if (n < 0) { cout << "n must be non-negative\n"; return; }
    a = ((a % m) + m) % m;                  // handles negative a

    if (n <= LINEAR_LIMIT) {
        calls = 0;
        long long l = powLinear(a, n, m);
        cout << "linear: " << l << " (calls: " << calls << ")\n";
    } else {
        cout << "linear: skipped, n is too large (would need " << n + 1
             << " nested calls -> stack overflow)\n";
    }
    calls = 0;
    long long f = powFast(a, n, m);
    cout << "fast:   " << f << " (calls: " << calls << ")\n";
}

// ===================== Task 4: G(n) = G(n-1) + G(n-2) =====================
const long long G_LIMIT = 45;   // calls grow like 1.618^n

long long G(long long n, long long p, long long q) {
    calls++;
    if (n == 0) return p;
    if (n == 1) return q;
    return G(n - 1, p, q) + G(n - 2, p, q);
}

void task4() {
    long long p, q, n;
    cout << "Enter p, q, n: ";
    if (!(cin >> p >> q >> n)) { cout << "Invalid input\n"; return; }
    if (n < 0) { cout << "n must be non-negative\n"; return; }
    if (n > G_LIMIT) { cout << "n is too large for the naive recursion (max " << G_LIMIT << ")\n"; return; }
    if (p > 1000000000 || p < -1000000000 || q > 1000000000 || q < -1000000000) {
        cout << "|p| and |q| must be at most 1e9 (overflow)\n"; return;
    }
    calls = 0;
    long long r = G(n, p, q);
    cout << r << " (calls: " << calls << ")\n";
}

// ===================== Task 5: mystery (only to check the hand trace) =====================
void mystery(int n) {
    calls++;
    if (n <= 0) return;
    cout << n << " ";
    mystery(n - 2);
    cout << n << " ";
}

void task5() {
    long long n;
    cout << "Enter n (your v + 3 = 10): ";
    if (!(cin >> n)) { cout << "Invalid input\n"; return; }
    if (n > 100000) { cout << "n is too large\n"; return; }
    calls = 0;
    mystery((int)n);
    cout << "\n(calls: " << calls << ")\n";
}

// ===================== Task 6: Tower of Hanoi =====================
const int PRINT_LIMIT = 20;
long long moves = 0;

void hanoi(int n, char from, char to, char via) {
    calls++;
    if (n == 0) return;                     // nothing to move
    hanoi(n - 1, from, via, to);            // top n-1 disks out of the way
    cout << "disk " << n << ": " << from << " -> " << to << "\n";
    moves++;
    hanoi(n - 1, via, to, from);            // put them back on top
}

// counts moves without printing: M(n) = 2*M(n-1) + 1
long long countMoves(int n) {
    calls++;
    if (n == 0) return 0;
    return 2 * countMoves(n - 1) + 1;
}

void task6() {
    long long n;
    cout << "Enter number of disks: ";
    if (!(cin >> n)) { cout << "Invalid input\n"; return; }
    if (n < 0) { cout << "n must be non-negative\n"; return; }
    if (n > 62) { cout << "n is too large (number of moves does not fit in 64 bits)\n"; return; }
    calls = 0; moves = 0;
    if (n <= PRINT_LIMIT) {
        hanoi((int)n, 'A', 'C', 'B');
        cout << moves << " (calls: " << calls << ")\n";
    } else {
        long long m = countMoves((int)n);
        cout << "Too many moves to print. Number of moves: " << m << " (calls: " << calls << ")\n";
    }
}

// ===================== Task 7 (v = 7): k-element subsets of {1..n} =====================
const int SUB_LIMIT = 25;
long long subsetCount = 0;
string subsetOut;

// i = next number we may take, left = how many we still need, cur = chosen so far
void subsets(int i, int n, int left, const string& cur) {
    calls++;
    if (left == 0) {                        // subset is complete
        subsetOut += "{" + cur + "} ";
        subsetCount++;
        return;
    }
    if (n - i + 1 < left) return;           // not enough numbers left
    string withI = cur.empty() ? to_string(i) : cur + "," + to_string(i);
    subsets(i + 1, n, left - 1, withI);     // take i
    subsets(i + 1, n, left, cur);           // skip i
}

void task7() {
    long long n, k;
    cout << "Enter n and k: ";
    if (!(cin >> n >> k)) { cout << "Invalid input\n"; return; }
    if (n < 0 || k < 0) { cout << "n and k must be non-negative\n"; return; }
    if (n > SUB_LIMIT) { cout << "n is too large to print all subsets (max " << SUB_LIMIT << ")\n"; return; }
    if (k > n) { cout << "0 subsets (k is larger than n)\n"; return; }
    calls = 0; subsetCount = 0; subsetOut = "";
    subsets(1, (int)n, (int)k, "");
    if (!subsetOut.empty()) subsetOut.pop_back();
    cout << subsetCount << " subsets: " << subsetOut << "\n";
    cout << "(calls: " << calls << ")\n";
}

// ===================== Menu (recursive, no loops) =====================
void menu() {
    cout << "\nChoose task (1-7, 0 = exit): ";
    int t;
    if (!(cin >> t) || t == 0) return;      // stop on 0 or end of input
    switch (t) {
        case 1: task1(); break;
        case 2: task2(); break;
        case 3: task3(); break;
        case 4: task4(); break;
        case 5: task5(); break;
        case 6: task6(); break;
        case 7: task7(); break;
        default: cout << "No such task\n";
    }
    if (!cin) { cin.clear(); cin.ignore(1000, '\n'); }   // recover after bad input
    menu();                                  // ask again
}

int main() {
    menu();
    return 0;
}
