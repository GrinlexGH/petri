#include <cstddef>
#include <iostream>
#include <string>

int Task2() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int k = 0;
    std::string number;
    std::cin >> k >> number;

    std::size_t toRemove = number.size() - k;

    std::string out;
    out.reserve(number.size() - toRemove);

    for (char c : number) {
        while (!out.empty() && toRemove > 0 && c > out.back()) {
            out.pop_back();
            --toRemove;
        }
        out.push_back(c);
    }

    out.resize(k);

    std::cout << out << '\n';

    return 0;
}
