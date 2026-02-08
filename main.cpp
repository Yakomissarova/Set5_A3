#include <iostream>
#include <unordered_set>
#include <vector>
#include <string>

#include "RandomStreamGen.h"
#include "HashFuncGen.h"
#include "HyperLogLog.h"

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    RandomStreamGen gen(42);
    gen.generate(20000);
    //хеш
    HashFuncGen hf(123);
    // HLL
    int B = 10;
    HyperLogLog hll(B);

    auto points = gen.splitPointsByStep(10);
    const auto& stream = gen.stream();

    cout << "B=" << B << ", q=" << hll.registers() << "\n";
    cout << "t\tprocessed\tF0_exact\tNt_est\n";

    size_t prev = 0;
    unordered_set<string> exact_set;
    exact_set.reserve(stream.size() * 2);

    for (size_t cnt : points) {
        for (size_t i = prev; i < cnt; ++i) {
            const string& s = stream[i];
            exact_set.insert(s);
            hll.add(hf(s));
        }
        prev = cnt;

        size_t F0 = exact_set.size();
        double Nt = hll.estimate();

        cout << (cnt) << "\t" << cnt << "\t\t" << F0 << "\t\t" << Nt << "\n";
    }
}
