// Lab 1 - Activity 4: Logical equivalences
// Exhaustively verifies every law listed in the lab by comparing the
// left-hand side (LHS) and right-hand side (RHS) for all assignments.
//
// Build: g++ -std=c++17 -Wall -Wextra lab1-3.cpp -o lab1-3

#include <iostream>
#include <iomanip>
#include <initializer_list>
#include <string>
#include <vector>

using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

using Pred = bool (*)(bool, bool, bool);

struct Law {
    string name;
    int arity;   // number of variables that actually matter (2 or 3)
    Pred lhs;
    Pred rhs;
};

int main() {
    const vector<Law> laws = {
        // Identity
        {"Identity AND: p AND T = p", 2,
         [](bool p, bool, bool) { return p && true; },
         [](bool p, bool, bool) { return p; }},
        {"Identity OR:  p OR F  = p", 2,
         [](bool p, bool, bool) { return p || false; },
         [](bool p, bool, bool) { return p; }},

        // Domination
        {"Domination OR:  p OR T  = T", 2,
         [](bool p, bool, bool) { return p || true; },
         [](bool, bool, bool) { return true; }},
        {"Domination AND: p AND F = F", 2,
         [](bool p, bool, bool) { return p && false; },
         [](bool, bool, bool) { return false; }},

        // Idempotent
        {"Idempotent AND: p AND p = p", 2,
         [](bool p, bool, bool) { return p && p; },
         [](bool p, bool, bool) { return p; }},
        {"Idempotent OR:  p OR p  = p", 2,
         [](bool p, bool, bool) { return p || p; },
         [](bool p, bool, bool) { return p; }},

        // Double negation
        {"Double negation: NOT NOT p = p", 2,
         [](bool p, bool, bool) { return !!p; },
         [](bool p, bool, bool) { return p; }},

        // Commutative
        {"Commutative AND: p AND q = q AND p", 2,
         [](bool p, bool q, bool) { return p && q; },
         [](bool p, bool q, bool) { return q && p; }},
        {"Commutative OR:  p OR q  = q OR p", 2,
         [](bool p, bool q, bool) { return p || q; },
         [](bool p, bool q, bool) { return q || p; }},

        // Associative (need three variables)
        {"Associative AND: (p AND q) AND r = p AND (q AND r)", 3,
         [](bool p, bool q, bool r) { return (p && q) && r; },
         [](bool p, bool q, bool r) { return p && (q && r); }},
        {"Associative OR:  (p OR q) OR r  = p OR (q OR r)", 3,
         [](bool p, bool q, bool r) { return (p || q) || r; },
         [](bool p, bool q, bool r) { return p || (q || r); }},

        // Distributive
        {"Distributive: p AND (q OR r) = (p AND q) OR (p AND r)", 3,
         [](bool p, bool q, bool r) { return p && (q || r); },
         [](bool p, bool q, bool r) { return (p && q) || (p && r); }},
        {"Distributive: p OR (q AND r) = (p OR q) AND (p OR r)", 3,
         [](bool p, bool q, bool r) { return p || (q && r); },
         [](bool p, bool q, bool r) { return (p || q) && (p || r); }},

        // De Morgan
        {"De Morgan: NOT (p AND q) = NOT p OR NOT q", 2,
         [](bool p, bool q, bool) { return !(p && q); },
         [](bool p, bool q, bool) { return !p || !q; }},
        {"De Morgan: NOT (p OR q)  = NOT p AND NOT q", 2,
         [](bool p, bool q, bool) { return !(p || q); },
         [](bool p, bool q, bool) { return !p && !q; }},

        // Absorption
        {"Absorption: p OR (p AND q) = p", 2,
         [](bool p, bool q, bool) { return p || (p && q); },
         [](bool p, bool, bool) { return p; }},
        {"Absorption: p AND (p OR q) = p", 2,
         [](bool p, bool q, bool) { return p && (p || q); },
         [](bool p, bool, bool) { return p; }},

        // Negation
        {"Negation: p OR NOT p  = T", 2,
         [](bool p, bool, bool) { return p || !p; },
         [](bool, bool, bool) { return true; }},
        {"Negation: p AND NOT p = F", 2,
         [](bool p, bool, bool) { return p && !p; },
         [](bool, bool, bool) { return false; }},

        // Implication
        {"Implication: p -> q = NOT p OR q", 2,
         [](bool p, bool q, bool) { return implies(p, q); },
         [](bool p, bool q, bool) { return !p || q; }},
        {"Implication: NOT (p -> q) = p AND NOT q", 2,
         [](bool p, bool q, bool) { return !implies(p, q); },
         [](bool p, bool q, bool) { return p && !q; }},

        // Contraposition
        {"Contraposition: p -> q = NOT q -> NOT p", 2,
         [](bool p, bool q, bool) { return implies(p, q); },
         [](bool p, bool q, bool) { return implies(!q, !p); }},

        // Biconditional
        {"Biconditional: p <-> q = (p -> q) AND (q -> p)", 2,
         [](bool p, bool q, bool) { return p == q; },
         [](bool p, bool q, bool) { return implies(p, q) && implies(q, p); }},
        {"Biconditional: p <-> q = (p AND q) OR (NOT p AND NOT q)", 2,
         [](bool p, bool q, bool) { return p == q; },
         [](bool p, bool q, bool) { return (p && q) || (!p && !q); }},

        // XOR
        {"XOR: p XOR q = (p OR q) AND NOT (p AND q)", 2,
         [](bool p, bool q, bool) { return p != q; },
         [](bool p, bool q, bool) { return (p || q) && !(p && q); }},
        {"XOR: p XOR q = NOT (p <-> q)", 2,
         [](bool p, bool q, bool) { return p != q; },
         [](bool p, bool q, bool) { return !(p == q); }},
    };

    bool allLawsHold = true;

    for (const Law& law : laws) {
        bool lawHolds = true;
        cout << '\n' << law.name << '\n';
        cout << "p q" << (law.arity == 3 ? " r" : "  ")
             << " | LHS RHS Equal\n";

        for (bool p : {true, false})
            for (bool q : {true, false})
                for (bool r : (law.arity == 3
                                   ? initializer_list<bool>{true, false}
                                   : initializer_list<bool>{true})) {
                    bool lhs = law.lhs(p, q, r);
                    bool rhs = law.rhs(p, q, r);
                    bool equal = (lhs == rhs);
                    cout << tf(p) << ' ' << tf(q) << ' ';
                    if (law.arity == 3) cout << tf(r) << ' ';
                    else                cout << "  ";
                    cout << "| " << tf(lhs) << "   " << tf(rhs)
                         << "   " << (equal ? "yes" : "NO") << '\n';
                    lawHolds = lawHolds && equal;
                }

        cout << "Law holds: " << (lawHolds ? "YES" : "NO") << '\n';
        allLawsHold = allLawsHold && lawHolds;
    }

    cout << "\nAll equivalences verified: "
         << (allLawsHold ? "YES" : "NO") << '\n';
    return allLawsHold ? 0 : 1;
}
