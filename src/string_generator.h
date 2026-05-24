#pragma once
#include <string>
#include <vector>
#include <random>
#include <algorithm>

class StringGenerator {
public:
    StringGenerator(uint64_t seed = 42) : rng(seed) {}

    std::vector<std::string> randomArray(int n, int minLen, int maxLen) {
        std::vector<std::string> out;
        out.reserve(n);
        for (int i = 0; i < n; i++) out.push_back(makeString(minLen, maxLen));
        return out;
    }

    std::vector<std::string> reverseSortedArray(int n, int minLen, int maxLen) {
        auto v = randomArray(n, minLen, maxLen);
        std::sort(v.begin(), v.end(), std::greater<std::string>());
        return v;
    }

    std::vector<std::string> nearlySortedArray(int n, int minLen, int maxLen, double disorder = 0.05) {
        auto v = randomArray(n, minLen, maxLen);
        std::sort(v.begin(), v.end());
        int swaps = std::max(1, (int)(n * disorder));
        std::uniform_int_distribution<int> dist(0, n - 1);
        for (int s = 0; s < swaps; s++) {
            int i = dist(rng), j = dist(rng);
            std::swap(v[i], v[j]);
        }
        return v;
    }

    std::vector<std::string> commonPrefixArray(int n, int minLen, int maxLen, const std::string& prefix) {
        std::vector<std::string> out;
        out.reserve(n);
        for (int i = 0; i < n; i++) {
            out.push_back(prefix + makeString(std::max(1, minLen - (int)prefix.size()),
                                              std::max(1, maxLen - (int)prefix.size())));
        }
        return out;
    }

    static constexpr int alphabetSize() { return 75; }

private:
    static constexpr const char* alphabet =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz"
        "0123456789"
        "!@#%:;^&*()-.";

    std::string makeString(int minLen, int maxLen) {
        std::uniform_int_distribution<int> lenD(minLen, maxLen);
        int len = lenD(rng);
        std::string s(len, ' ');
        std::uniform_int_distribution<int> ch(0, alphabetSize() - 1);
        for (int k = 0; k < len; k++) s[k] = alphabet[ch(rng)];
        return s;
    }

    std::mt19937_64 rng;
};
