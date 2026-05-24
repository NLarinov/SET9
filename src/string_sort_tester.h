#pragma once
#include <chrono>
#include <string>
#include <vector>
#include <functional>
#include <algorithm>
#include "sorts/common.h"

struct TestResult {
    double medianMicros = 0;
    long long charCmp = 0;
    bool correct = true;
};

class StringSortTester {
public:
    using SortFn = std::function<void(std::vector<std::string>&, SortCtx&)>;

    TestResult measure(const SortFn& sortFn,
                       const std::vector<std::string>& input,
                       int repeats) {
        std::vector<double> times;
        times.reserve(repeats);
        long long charCmp = 0;
        bool correct = true;
        std::vector<std::string> reference = input;
        std::sort(reference.begin(), reference.end());

        for (int r = 0; r < repeats; r++) {
            std::vector<std::string> arr = input;
            SortCtx ctx;
            auto t0 = std::chrono::steady_clock::now();
            sortFn(arr, ctx);
            auto t1 = std::chrono::steady_clock::now();
            double us = std::chrono::duration<double, std::micro>(t1 - t0).count();
            times.push_back(us);
            if (r == 0) {
                charCmp = ctx.charCmp;
                if (arr != reference) correct = false;
            }
        }
        std::sort(times.begin(), times.end());
        double med = times[times.size() / 2];
        return {med, charCmp, correct};
    }
};
