#pragma once
#include "common.h"
#include "string_quick.h"

namespace msd {

inline void radix(std::vector<std::string>& a, int lo, int hi, int d,
                  std::vector<std::string>& aux, SortCtx& ctx) {
    if (hi - lo <= 1) return;
    const int R = 257;
    std::vector<int> cnt(R + 1, 0);
    for (int i = lo; i < hi; i++) cnt[charAt(a[i], d) + 2]++;
    for (int k = 0; k < R; k++) cnt[k + 1] += cnt[k];
    std::vector<int> starts = cnt;
    for (int i = lo; i < hi; i++) {
        int b = charAt(a[i], d) + 1;
        aux[lo + cnt[b]++] = std::move(a[i]);
    }
    for (int i = lo; i < hi; i++) a[i] = std::move(aux[i]);
    for (int k = 1; k < R; k++) {
        radix(a, lo + starts[k], lo + starts[k + 1], d + 1, aux, ctx);
    }
}

inline void sort(std::vector<std::string>& a, SortCtx& ctx) {
    if (a.size() <= 1) return;
    std::vector<std::string> aux(a.size());
    radix(a, 0, (int)a.size(), 0, aux, ctx);
}

inline void radixQuick(std::vector<std::string>& a, int lo, int hi, int d,
                       std::vector<std::string>& aux, SortCtx& ctx, int threshold) {
    if (hi - lo <= 1) return;
    if (hi - lo < threshold) { strq::sort3(a, lo, hi, d, ctx); return; }
    const int R = 257;
    std::vector<int> cnt(R + 1, 0);
    for (int i = lo; i < hi; i++) cnt[charAt(a[i], d) + 2]++;
    for (int k = 0; k < R; k++) cnt[k + 1] += cnt[k];
    std::vector<int> starts = cnt;
    for (int i = lo; i < hi; i++) {
        int b = charAt(a[i], d) + 1;
        aux[lo + cnt[b]++] = std::move(a[i]);
    }
    for (int i = lo; i < hi; i++) a[i] = std::move(aux[i]);
    for (int k = 1; k < R; k++) {
        radixQuick(a, lo + starts[k], lo + starts[k + 1], d + 1, aux, ctx, threshold);
    }
}

inline void sortQuick(std::vector<std::string>& a, SortCtx& ctx, int threshold = 74) {
    if (a.size() <= 1) return;
    std::vector<std::string> aux(a.size());
    radixQuick(a, 0, (int)a.size(), 0, aux, ctx, threshold);
}

}
