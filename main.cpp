#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

struct Instruction {
    string res, op1, op, op2;
    string toString() const {
        return op.empty() ? res + " = " + op1 : res + " = " + op1 + " " + op + " " + op2;
    }
};

class IntermediateGenerator {
    int temp = 1;
    vector<Instruction> code, optimized;
    string newTemp() { return "t" + to_string(temp++); }
public:
    void generate() {
        string t1 = newTemp();
        code.push_back({t1, "a", "+", "b"});
        code.push_back({"z", t1, "*", t1});
    }
    void optimize() {
        unordered_map<string,string> seen;
        for (auto &i : code) {
            string expr = i.op1 + i.op + i.op2;
            if (!i.op.empty() && seen.count(expr))
                optimized.push_back({i.res, seen[expr], "", ""});
            else {
                optimized.push_back(i);
                if (!i.op.empty()) seen[expr] = i.res;
            }
        }
    }
    void show() {
        cout << "=== Código Intermedio ===" << endl;
        for (auto &i : code) cout << i.toString() << endl;
        cout << "\n=== Código Optimizado ===" << endl;
        for (auto &i : optimized) cout << i.toString() << endl;
    }
};

int main() {
    IntermediateGenerator g;
    g.generate();
    g.optimize();
    g.show();
    return 0;
}
