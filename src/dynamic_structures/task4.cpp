#include <iomanip>
#include <iostream>

int Task4() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    double a = 0.0;
    std::cin >> n >> a;

    double left = 0.0;
    double right = a;
    double answer = 0.0;

    for (int iter = 0; iter < 100; ++iter) {
        double mid = (left + right) / 2.0;

        double prev2 = a;
        double prev1 = mid;
        bool valid = true;

        for (int i = 2; i < n; ++i) {
            double cur = 2.0 * prev1 - prev2 + 2.0;
            if (cur <= 0.0) {
                valid = false;
                break;
            }
            prev2 = prev1;
            prev1 = cur;
        }

        if (valid) {
            right = mid;
            answer = prev1;
        } else {
            left = mid;
        }
    }

    std::cout << std::fixed << std::setprecision(2) << answer << '\n';
    return 0;
}
