#include <chrono>
#include <iostream>
#include <random>
#include <vector>

#include "sort.h"

constexpr int kMaxSize = 64;
constexpr int kArrays = 2000;
constexpr int kRepeats = 51;

template <typename Sorter>
double measure(const std::vector<int>& source, int size, Sorter sorter) {
  std::vector<int> work;
  double best = 0;
  for (int repeat = 0; repeat < kRepeats; ++repeat) {
    work = source;
    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < kArrays; ++i) {
      sorter(work.data() + i * size, work.data() + (i + 1) * size);
    }
    auto finish = std::chrono::steady_clock::now();
    double time =
        std::chrono::duration<double, std::nano>(finish - start).count() /
        kArrays;
    if (repeat == 0 || time < best) {
      best = time;
    }
  }
  return best;
}

int main() {
  auto comp = [](int a, int b) { return a < b; };
  auto insertion = [comp](int* first, int* last) {
    insertionSort(first, last, comp);
  };
  auto quick = [comp](int* first, int* last) {
    quickSort(first, last, comp, 1);
  };

  std::mt19937 generator(12345);
  std::uniform_int_distribution<int> distribution(0, 1000000);

  std::cout << "size,insertion_reversed,quick_reversed,insertion_random,"
               "quick_random\n";
  for (int size = 2; size <= kMaxSize; ++size) {
    std::vector<int> reversed(size * kArrays);
    std::vector<int> random(size * kArrays);
    for (int i = 0; i < size * kArrays; ++i) {
      reversed[i] = size - i % size;
      random[i] = distribution(generator);
    }
    std::cout << size << ',' << measure(reversed, size, insertion) << ','
              << measure(reversed, size, quick) << ','
              << measure(random, size, insertion) << ','
              << measure(random, size, quick) << '\n';
  }
  return 0;
}
