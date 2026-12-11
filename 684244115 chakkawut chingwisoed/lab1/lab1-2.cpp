// Lab 1 - Activity 3: Compound propositions
// Uses three variables p, q, r and prints all 2^3 = 8 assignments with
// intermediate columns for (p && q) || !r, !(p || q), and (p && q) -> r.
//
// Build: g++ -std=c++17 -Wall -Wextra lab1-2.cpp -o lab1-2

#include <iostream>
#include <initializer_list>
#include <iomanip>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }

// Mathematical implication: p -> q is equivalent to !p || q.
bool implies(bool p, bool q) { return !p || q; }

int main() {
    for (const char* h : {"p", "q", "r", "p AND q", "NOT r",
                          "(p AND q) OR NOT r", "NOT (p OR q)",
                          "(p AND q)->r"})
        cout << setw(20) << h;
    cout << '\n';

    // 2^3 = 8 assignments; p varies slowest, r varies fastest (T before F)
    for (bool p : {true, false})
        for (bool q : {true, false})
            for (bool r : {true, false}) {
                bool pAndQ = p && q;
                cout << setw(20) << tf(p)
                     << setw(20) << tf(q)
                     << setw(20) << tf(r)
                     << setw(20) << tf(pAndQ)                     // intermediate
                     << setw(20) << tf(!r)                        // intermediate
                     << setw(20) << tf(pAndQ || !r)               // expression 1
                     << setw(20) << tf(!(p || q))                 // expression 2
                     << setw(20) << tf(implies(pAndQ, r))         // expression 3
                     << '\n';
            }
    return 0;
}
