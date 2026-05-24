#include <iostream>
#include <fstream>
#include <iomanip>
#include "string_generator.h"
#include "string_sort_tester.h"
#include "sorts/std_quick.h"
#include "sorts/std_merge.h"
#include "sorts/string_merge.h"
#include "sorts/string_quick.h"
#include "sorts/msd_radix.h"

int main(int argc, char** argv) {
    int repeats = 5;
    int stepSize = 100;
    int maxN = 3000;
    int minLen = 10, maxLen = 200;
    std::string outPath = "data/results.csv";
    if (argc > 1) outPath = argv[1];

    StringGenerator gen(42);
    StringSortTester tester;

    auto bigRandom   = gen.randomArray(maxN, minLen, maxLen);
    auto bigReversed = gen.reverseSortedArray(maxN, minLen, maxLen);
    auto bigNearly   = gen.nearlySortedArray(maxN, minLen, maxLen, 0.05);

    struct Algo {
        std::string name;
        StringSortTester::SortFn fn;
    };
    std::vector<Algo> algos = {
        {"std_quick",  [](auto& a, auto& c){ stdq::sort(a, c); }},
        {"std_merge",  [](auto& a, auto& c){ stdm::sort(a, c); }},
        {"str_quick",  [](auto& a, auto& c){ strq::sort(a, c); }},
        {"str_merge",  [](auto& a, auto& c){ strm::sort(a, c); }},
        {"msd_radix",  [](auto& a, auto& c){ msd::sort(a, c); }},
        {"msd_quick",  [](auto& a, auto& c){ msd::sortQuick(a, c, 74); }},
    };

    struct DataSet {
        std::string name;
        const std::vector<std::string>* src;
    };
    std::vector<DataSet> sets = {
        {"random",   &bigRandom},
        {"reversed", &bigReversed},
        {"nearly",   &bigNearly},
    };

    std::ofstream out(outPath);
    if (!out) {
        std::cerr << "cannot open " << outPath << "\n";
        return 1;
    }
    out << "algorithm,dataset,n,median_micros,char_comparisons,correct\n";

    std::cerr << "running benchmark: repeats=" << repeats
              << " sizes=" << stepSize << ".." << maxN
              << " algos=" << algos.size()
              << " datasets=" << sets.size() << "\n";

    int total = (maxN / stepSize) * (int)algos.size() * (int)sets.size();
    int done = 0;

    for (const auto& algo : algos) {
        for (const auto& ds : sets) {
            for (int n = stepSize; n <= maxN; n += stepSize) {
                std::vector<std::string> arr(ds.src->begin(), ds.src->begin() + n);
                TestResult r = tester.measure(algo.fn, arr, repeats);
                out << algo.name << ',' << ds.name << ',' << n << ','
                    << std::fixed << std::setprecision(3) << r.medianMicros << ','
                    << r.charCmp << ',' << (r.correct ? 1 : 0) << '\n';
                done++;
                if (done % 30 == 0 || done == total) {
                    std::cerr << "  " << done << "/" << total
                              << " (" << algo.name << " " << ds.name << " n=" << n << ")\n";
                }
            }
        }
    }
    std::cerr << "wrote " << outPath << "\n";
    return 0;
}
