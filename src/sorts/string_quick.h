#pragma once
#include "common.h"

namespace strq {

inline void sort3(std::vector<std::string>& a, int lo, int hi, int d, SortCtx& ctx) {
    if (hi - lo <= 1) return;
    int mid = lo + (hi - lo) / 2;
    int c1 = charAt(a[lo], d), c2 = charAt(a[mid], d), c3 = charAt(a[hi-1], d);
    ctx.charCmp += 3;
    int medIdx;
    if (c1 <= c2) {
        if (c2 <= c3) medIdx = mid;
        else if (c1 <= c3) medIdx = hi - 1;
        else medIdx = lo;
    } else {
        if (c1 <= c3) medIdx = lo;
        else if (c2 <= c3) medIdx = hi - 1;
        else medIdx = mid;
    }
    std::swap(a[lo], a[medIdx]);
    int v = charAt(a[lo], d);
    int lt = lo, gt = hi - 1, i = lo + 1;
    while (i <= gt) {
        int t = charAt(a[i], d);
        ctx.charCmp++;
        if (t < v) { std::swap(a[lt], a[i]); lt++; i++; }
        else if (t > v) { std::swap(a[i], a[gt]); gt--; }
        else { i++; }
    }
    sort3(a, lo, lt, d, ctx);
    if (v >= 0) sort3(a, lt, gt + 1, d + 1, ctx);
    sort3(a, gt + 1, hi, d, ctx);
}

inline void sort(std::vector<std::string>& a, SortCtx& ctx) {
    if (a.size() > 1) sort3(a, 0, (int)a.size(), 0, ctx);
}

}
