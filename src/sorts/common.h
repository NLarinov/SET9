#pragma once
#include <string>
#include <vector>
#include <cstdint>

struct SortCtx {
    long long charCmp = 0;
};

inline int cmpStrCount(const std::string& a, const std::string& b, SortCtx& ctx) {
    int na = (int)a.size(), nb = (int)b.size();
    int n = na < nb ? na : nb;
    int i = 0;
    while (i < n) {
        ctx.charCmp++;
        if (a[i] != b[i]) return (int)(unsigned char)a[i] - (int)(unsigned char)b[i];
        i++;
    }
    return na - nb;
}

inline int lcpCompareCount(const std::string& a, const std::string& b, int& h, SortCtx& ctx) {
    int na = (int)a.size(), nb = (int)b.size();
    int n = na < nb ? na : nb;
    while (h < n) {
        ctx.charCmp++;
        if (a[h] != b[h]) return (int)(unsigned char)a[h] - (int)(unsigned char)b[h];
        h++;
    }
    return na - nb;
}

inline int charAt(const std::string& s, int d) {
    return d < (int)s.size() ? (int)(unsigned char)s[d] : -1;
}
