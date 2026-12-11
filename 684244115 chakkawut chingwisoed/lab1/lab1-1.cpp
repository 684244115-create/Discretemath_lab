// Lab 1 - Activity 1: Fundamental connectives
// Generates the truth table for negation, AND, OR, XOR, implication,
// biconditional, NAND, and NOR for two propositions p and q.
//
// Build: g++ -std=c++17 -Wall -Wextra lab1-1.cpp -o lab1-1

#include <iostream>
#include <initializer_list>
#include <iomanip>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }

// Mathematical implication p -> q is equivalent to !p || q.
// Do NOT use the C++ operator -> (it is for pointers, not logic).
bool implies(bool p, bool q) { return !p || q; }

int main() {
    // Header row
    for (const char* h : {"p", "q", "!p", "!q", "AND", "OR", "XOR",
                          "p->q", "p<->q", "NAND", "NOR"})
        cout << setw(8) << h;
    cout << '\n';

    // 2^2 = 4 assignments, T printed before F
    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool v : {p, q, !p, !q,
                           p && q,          // conjunction
                           p || q,          // inclusive disjunction
                           p != q,          // exclusive disjunction (XOR)
                           implies(p, q),   // conditional
                           p == q,          // biconditional
                           !(p && q),       // NAND
                           !(p || q)})      // NOR
                cout << setw(8) << tf(v);
            cout << '\n';
        }
    }
    return 0;
}
