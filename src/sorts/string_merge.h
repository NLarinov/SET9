#pragma once
#include "common.h"

namespace strm {

inline int lcpCmp(const std::string& a, const std::string& b, SortCtx& ctx) {
    int h = 0;
    return lcpCompareCount(a, b, h, ctx);
}

inline void mrg(std::vector<std::string>& a, int l, int m, int r,
                std::vector<std::string>& buf, SortCtx& ctx) {
    int i = l, j = m, k = l;
    while (i < m && j < r) {
        if (lcpCmp(a[i], a[j], ctx) <= 0) buf[k++] = std::move(a[i++]);
        else buf[k++] = std::move(a[j++]);
    }
    while (i < m) buf[k++] = std::move(a[i++]);
    while (j < r) buf[k++] = std::move(a[j++]);
    for (int t = l; t < r; t++) a[t] = std::move(buf[t]);
}

inline void msort(std::vector<std::string>& a, int l, int r,
                  std::vector<std::string>& buf, SortCtx& ctx) {
    if (r - l <= 1) return;
    int m = (l + r) / 2;
    msort(a, l, m, buf, ctx);
    msort(a, m, r, buf, ctx);
    mrg(a, l, m, r, buf, ctx);
}

inline void sort(std::vector<std::string>& a, SortCtx& ctx) {
    if (a.size() <= 1) return;
    std::vector<std::string> buf(a.size());
    msort(a, 0, (int)a.size(), buf, ctx);
}

}
