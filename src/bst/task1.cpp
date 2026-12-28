#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

bool Can(std::vector<long long>& a, int k, long long dist) {
    int count = 1;
    long long last = a[0];
    for (std::size_t i = 1; i < a.size(); i++) {
        if (a[i] - last >= dist) {
            count++;
            last = a[i];
            if (count == k) {
                return true;
            }
        }
    }
    return false;
}

int Task1() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    int k = 0;
    std::cin >> n >> k;

    std::vector<long long> huinya(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> huinya[i];
    }

    std::ranges::sort(huinya);

    long long l = 0;
    long long r = huinya.back() - huinya.front();
    long long ans;

    while (l <= r) {
        long long mid = l + (r - l) / 2;
        if (Can(huinya, k, mid)) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }

    std::cout << ans << "\n";

    return 0;
}
