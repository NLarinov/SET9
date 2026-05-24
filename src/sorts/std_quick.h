#pragma once
#include "common.h"

namespace stdq {

inline int median3(std::vector<std::string>& a, int lo, int hi, SortCtx& ctx) {
    int mid = lo + (hi - lo) / 2;
    int last = hi - 1;
    int c12 = cmpStrCount(a[lo], a[mid], ctx);
    int c13 = cmpStrCount(a[lo], a[last], ctx);
    int c23 = cmpStrCount(a[mid], a[last], ctx);
    if (c12 <= 0) {
        if (c23 <= 0) return mid;
        return c13 <= 0 ? last : lo;
    } else {
        if (c13 <= 0) return lo;
        return c23 <= 0 ? last : mid;
    }
}

inline void qsort(std::vector<std::string>& a, int lo, int hi, SortCtx& ctx) {
    while (hi - lo > 1) {
        int p = median3(a, lo, hi, ctx);
        std::swap(a[lo], a[p]);
        std::string pivot = a[lo];
        int i = lo + 1, j = hi - 1;
        while (true) {
            while (i <= j && cmpStrCount(a[i], pivot, ctx) <= 0) i++;
            while (i <= j && cmpStrCount(a[j], pivot, ctx) > 0) j--;
            if (i > j) break;
            std::swap(a[i], a[j]);
            i++; j--;
        }
        std::swap(a[lo], a[j]);
        if (j - lo < hi - j - 1) {
            qsort(a, lo, j, ctx);
            lo = j + 1;
        } else {
            qsort(a, j + 1, hi, ctx);
            hi = j;
        }
    }
}

inline void sort(std::vector<std::string>& a, SortCtx& ctx) {
    if (a.size() > 1) qsort(a, 0, (int)a.size(), ctx);
}

}
