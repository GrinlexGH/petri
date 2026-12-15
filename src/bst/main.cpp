// #include <iostream>
// #include <vector>
// #include <cstdint>
// #include <algorithm>
// #include <ranges>
// #include <cstddef>
// using namespace std;

// struct Item {
//     int weight = 0;
//     int value = 0;
// };

// int main() {
//     std::ios_base::sync_with_stdio(false);
//     std::cin.tie(nullptr);

//     int n = 0, X = 0;
//     std::cin >> n >> X;


// }

#include <iostream>
#include <vector>
#include <cstdint>
#include <algorithm>
#include <ranges>
#include <cstddef>
using namespace std;

struct Item {
    int weight = 0;
    int value = 0;
};

int Counttt(std::vector<Item>& items, std::vector<std::vector<int>>& pref, int n, int bigW, std::vector<int> idx) {
    int cnt = 1;
    int i = n - 1;
    int j = bigW - 1;
    while (j >= 0 && i > 0) {
        if (pref[i][j] != pref[i-1][j]) {
            j = j - items[i].value;
            idx.push_back(i);
            cnt++;
        }
        if (i == 0 && pref[i-1][j] != 0) {
            cnt++;
        }
        i--;
    }
    return cnt;
}



int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0, wBig = 0;
    std::cin >> n >> wBig;
    std::vector<Item> items(n);
    for (int i = 0; i < n; i++) {
        std::cin >> items[i].weight >> items[i].value;
    }

    auto solve = [&]() -> std::vector<std::vector<int>>{
        std::vector<std::vector<int>> pref(n + 1, std::vector<int>(wBig + 1, 0));
        for (int i = 1; i <= n; i++) {
            int wt = items[i - 1].weight;
            int val = items[i - 1].value;
            for (int w = 0; w <= wBig; w++) {
                pref[i][w] = pref[i - 1][w];
                if (w >= wt) {
                    pref[i][w] = std::max(pref[i][w], pref[i - 1][w - wt] + val);
                }
            }
        }
        return pref;
    };

    auto pref = solve();
    std::vector<int> idx;
    int cnt = Counttt(items, pref, n, wBig, idx);
    items.erase(items.begin() + idx.back());
    while(cnt % 2 == 0 && idx.empty()) {
        pref = solve();
        cnt = Counttt(items, pref, n, wBig, idx);
        items.erase(items.begin() + idx.back());
    }

    if (cnt % 2 != 0 ) {
        std::cout << pref[n-1][wBig-1];

    }

}

// #include <iostream>
// #include <vector>
// #include <cstdint>
// #include <algorithm>
// #include <ranges>
// #include <cstddef>
// using namespace std;

// struct Input {
//     int id;
//     int s;
//     int f;
// };

// bool comp(const Input* a, const Input* b) {
//     if (a->s == b->s) {
//         return b->f <= a->f;
//     }
//     return a->s <= b->s;
// }

// void Merge(Input* l, const Input* mid, const Input* r) {
//     const std::size_t n = r - l;
//     std::vector<Input> tmp(n);

//     const Input* i = l;
//     const Input* j = mid;
//     Input* k = tmp.data();

//     while (i != mid && j != r) {
//         if (comp(i, j)) {
//             *k = *i;
//             ++i;
//         } else {
//             *k = *j;
//             ++j;
//         }
//         ++k;
//     }

//     while (i < mid) {
//         *k = *i;
//         ++i;
//         ++k;
//     }

//     while (j < r) {
//         *k = *j;
//         ++j;
//         ++k;
//     }

//     for (std::size_t q = 0; q < n; ++q) {
//         *l = tmp[q];
//         ++l;
//     }
// }

// void MergeSort(Input* l, Input* r) {
//     if (r - l <= 1) {
//         return;
//     }

//     MergeSort(l, l + (r - l) / 2);
//     MergeSort(l + (r - l) / 2, r);
//     Merge(l, l + (r - l) / 2, r);
// }


// int main() {
//     ios_base::sync_with_stdio(false);
//     cin.tie(nullptr);

//     int n = 0;
//     cin >> n;

//     vector<Input> huinya(n);
//     for (int i = 0; i < n; ++i) {
//         std::cin >> huinya[i].id >> huinya[i].s >> huinya[i].f;
//     }

//     // MergeSort(huinya.data(), huinya.data() + huinya.size());
//     std::ranges::sort(huinya, [&](const Input& a, const Input& b) {
//         if (a.s == b.s) {
//             if (a.f == b.f) {
//                 return a.id < b.id;
//             }
//             return a.f < b.f;
//         }
//         return a.s < b.s;
//     });
//     for (int i = 0; i < n; ++i) {
//         std::cout << huinya[i].id << ' ' << huinya[i].s << ' ' << huinya[i].f << '\n';
//     }
// }


// #include <algorithm>
// #include <iostream>
// #include <vector>

// using namespace std;

// struct Order {
//     int s, f;
//     long long v;
// };

// int main() {
    // ios_base::sync_with_stdio(false);
    // cin.tie(nullptr);

//     int n;
//     cin >> n;

//     vector<Order> a(n);
//     for (int i = 0; i < n; ++i) {
//         cin >> a[i].s >> a[i].f >> a[i].v;
//     }

//     sort(a.begin(), a.end(), [](const Order& x, const Order& y) {
//         return x.f < y.f;
//     });

//     vector<int> ends(n);
//     for (int i = 0; i < n; ++i) {
//         ends[i] = a[i].f;
//     }

//     vector<long long> dp(n + 1, 0);
//     for (int i = 0; i < n; ++i) {
//         int cnt = upper_bound(ends.begin(), ends.begin() + i, a[i].s) - ends.begin();
//         dp[i + 1] = max(dp[i], a[i].v + dp[cnt]);
//     }

//     cout << dp[n] << '\n';
//     return 0;
// }
