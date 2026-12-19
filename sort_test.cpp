#include "sort.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <random>
#include <string>
#include <vector>

namespace {

bool lessInt(const int& a, const int& b) { return a < b; }

struct GreaterInt {
  bool operator()(int a, int b) const { return a > b; }
};

struct Person {
  std::string name;
  int age;
};

struct Counted {
  static int copies;

  Counted() = default;
  explicit Counted(int v) : value(v) {}
  Counted(const Counted& other) : value(other.value) { ++copies; }
  Counted(Counted&& other) noexcept : value(other.value) {}
  Counted& operator=(const Counted& other) {
    value = other.value;
    ++copies;
    return *this;
  }
  Counted& operator=(Counted&& other) noexcept {
    value = other.value;
    return *this;
  }

  int value = 0;
};

int Counted::copies = 0;

std::vector<int> randomInts(int size, int max_value, unsigned seed) {
  std::mt19937 generator(seed);
  std::uniform_int_distribution<int> distribution(0, max_value);
  std::vector<int> values(size);
  for (int& value : values) {
    value = distribution(generator);
  }
  return values;
}

std::vector<std::string> randomStrings(int size, int distinct, unsigned seed) {
  std::vector<std::string> values;
  for (int number : randomInts(size, distinct, seed)) {
    values.push_back("string that does not fit into the small buffer #" +
                     std::to_string(number));
  }
  return values;
}

template <typename T, typename Compare>
void expectSorted(std::vector<T> values, Compare comp) {
  std::vector<T> expected = values;
  std::sort(expected.begin(), expected.end(), comp);
  sort(values.data(), values.data() + values.size(), comp);
  EXPECT_EQ(values, expected);
}

TEST(SortTest, EmptyRange) {
  int* empty = nullptr;
  sort(empty, empty, lessInt);

  int a[] = {3, 1, 2};
  sort(a, a, lessInt);
  EXPECT_EQ(a[0], 3);
  EXPECT_EQ(a[1], 1);
  EXPECT_EQ(a[2], 2);
}

TEST(SortTest, SingleElement) {
  int a[] = {5};
  sort(a, a + 1, lessInt);
  EXPECT_EQ(a[0], 5);
}

TEST(SortTest, TwoElements) {
  int a[] = {2, 1};
  sort(a, a + 2, lessInt);
  EXPECT_EQ(a[0], 1);
  EXPECT_EQ(a[1], 2);

  int b[] = {1, 2};
  sort(b, b + 2, lessInt);
  EXPECT_EQ(b[0], 1);
  EXPECT_EQ(b[1], 2);
}

TEST(SortTest, ExampleFromTask) {
  int a[100];
  for (int i = 0; i < 100; ++i) {
    a[i] = (i * 37 + 11) % 100;
  }
  sort(a, a + 100, [](int a, int b) { return a < b; });
  for (int i = 0; i < 100; ++i) {
    EXPECT_EQ(a[i], i);
  }
}

TEST(SortTest, EverySizeAroundThreshold) {
  for (int size = 0; size <= 4 * kInsertionSortThreshold + 100; ++size) {
    expectSorted(randomInts(size, 1000, size), lessInt);
  }
}

TEST(SortTest, SortedInput) {
  for (int size : {2, 3, 10, 100, 1000}) {
    std::vector<int> values(size);
    for (int i = 0; i < size; ++i) {
      values[i] = i;
    }
    expectSorted(values, lessInt);
  }
}

TEST(SortTest, ReversedInput) {
  for (int size : {2, 3, 10, 100, 1000}) {
    std::vector<int> values(size);
    for (int i = 0; i < size; ++i) {
      values[i] = size - i;
    }
    expectSorted(values, lessInt);
  }
}

TEST(SortTest, AllEqual) {
  for (int size : {2, 3, 10, 100, 1000}) {
    expectSorted(std::vector<int>(size, 7), lessInt);
  }
}

TEST(SortTest, FewDistinctValues) {
  expectSorted(randomInts(1000, 1, 1), lessInt);
  expectSorted(randomInts(1000, 2, 2), lessInt);
  expectSorted(randomInts(1000, 9, 3), lessInt);
}

TEST(SortTest, NegativeAndExtremeValues) {
  std::vector<int> values = {0,  -1, 2147483647, -2147483647 - 1, 5, -5,
                             17, 0,  -1,         2147483647,      3, 3};
  for (int i = 0; i < 50; ++i) {
    values.push_back(-i * 1000);
    values.push_back(i * 999);
  }
  expectSorted(values, lessInt);
}

TEST(SortTest, Doubles) {
  std::vector<double> values;
  for (int number : randomInts(1000, 100000, 4)) {
    values.push_back(number / 7.0 - 5000.0);
  }
  expectSorted(values, [](double a, double b) { return a < b; });
}

TEST(SortTest, DescendingWithLambda) {
  expectSorted(randomInts(1000, 1000, 5), [](int a, int b) { return a > b; });
}

TEST(SortTest, FunctionObject) {
  expectSorted(randomInts(1000, 1000, 6), GreaterInt());
}

TEST(SortTest, FunctionPointer) {
  bool (*comp)(const int&, const int&) = lessInt;
  expectSorted(randomInts(1000, 1000, 7), comp);
}

TEST(SortTest, SubrangeLeavesRestUntouched) {
  std::vector<int> values = randomInts(300, 1000, 8);
  std::vector<int> expected = values;
  std::sort(expected.begin() + 50, expected.begin() + 250);
  sort(values.data() + 50, values.data() + 250, lessInt);
  EXPECT_EQ(values, expected);
}

TEST(SortTest, Strings) {
  auto comp = [](const std::string& a, const std::string& b) { return a < b; };
  expectSorted(randomStrings(5000, 1000000, 9), comp);
  expectSorted(randomStrings(5000, 10, 10), comp);
  expectSorted(std::vector<std::string>{"b", "", "abc", "a", "ab", ""}, comp);
}

TEST(SortTest, StringsByLength) {
  std::vector<std::string> values;
  for (int number : randomInts(1000, 40, 11)) {
    values.push_back(std::string(number, 'x'));
  }
  expectSorted(values, [](const std::string& a, const std::string& b) {
    return a.size() < b.size();
  });
}

TEST(SortTest, StructsByKey) {
  std::vector<Person> people;
  std::vector<int> ages = randomInts(2000, 100000000, 12);
  for (int i = 0; i < 2000; ++i) {
    people.push_back({"person " + std::to_string(ages[i]), ages[i]});
  }
  sort(people.data(), people.data() + people.size(),
       [](const Person& a, const Person& b) { return a.age < b.age; });
  for (int i = 0; i < 2000; ++i) {
    EXPECT_EQ(people[i].name, "person " + std::to_string(people[i].age));
    if (i > 0) {
      EXPECT_LE(people[i - 1].age, people[i].age);
    }
  }
  std::sort(ages.begin(), ages.end());
  for (int i = 0; i < 2000; ++i) {
    EXPECT_EQ(people[i].age, ages[i]);
  }
}

TEST(SortTest, LargeRandom) {
  expectSorted(randomInts(1000000, 1000000000, 13), lessInt);
}

TEST(SortTest, LargeSortedAndReversed) {
  std::vector<int> values(1000000);
  for (int i = 0; i < 1000000; ++i) {
    values[i] = i;
  }
  expectSorted(values, lessInt);
  std::reverse(values.begin(), values.end());
  expectSorted(values, lessInt);
}

TEST(SortTest, LargeWithRepeatedValues) {
  expectSorted(std::vector<int>(1000000, 1), lessInt);
  expectSorted(randomInts(1000000, 3, 14), lessInt);
  expectSorted(randomInts(1000000, 1000, 15), lessInt);
}

TEST(SortTest, LargeStrings) {
  expectSorted(
      randomStrings(200000, 1000000, 16),
      [](const std::string& a, const std::string& b) { return a < b; });
}

TEST(SortTest, ElementsAreMovedNotCopied) {
  const int size = 10000;
  std::vector<Counted> values;
  for (int number : randomInts(size, 1000000, 17)) {
    values.push_back(Counted(number));
  }
  Counted::copies = 0;
  sort(values.data(), values.data() + size,
       [](const Counted& a, const Counted& b) { return a.value < b.value; });
  EXPECT_LT(Counted::copies, size);
  for (int i = 1; i < size; ++i) {
    EXPECT_LE(values[i - 1].value, values[i].value);
  }
}

TEST(InsertionSortTest, SortsSmallRanges) {
  for (int size = 0; size <= 64; ++size) {
    std::vector<int> values = randomInts(size, 100, size);
    std::vector<int> expected = values;
    std::sort(expected.begin(), expected.end());
    insertionSort(values.data(), values.data() + size, lessInt);
    EXPECT_EQ(values, expected);
  }
}

TEST(InsertionSortTest, SortsStrings) {
  std::vector<std::string> values = randomStrings(200, 1000, 18);
  std::vector<std::string> expected = values;
  std::sort(expected.begin(), expected.end());
  insertionSort(
      values.data(), values.data() + values.size(),
      [](const std::string& a, const std::string& b) { return a < b; });
  EXPECT_EQ(values, expected);
}

TEST(InsertionSortTest, DoesNotCopyElements) {
  std::vector<Counted> values;
  for (int number : randomInts(100, 1000, 19)) {
    values.push_back(Counted(number));
  }
  Counted::copies = 0;
  insertionSort(
      values.data(), values.data() + values.size(),
      [](const Counted& a, const Counted& b) { return a.value < b.value; });
  EXPECT_EQ(Counted::copies, 0);
  for (std::size_t i = 1; i < values.size(); ++i) {
    EXPECT_LE(values[i - 1].value, values[i].value);
  }
}

TEST(QuickSortTest, WorksWithoutInsertionSort) {
  for (int size = 0; size <= 200; ++size) {
    std::vector<int> values = randomInts(size, 50, size);
    std::vector<int> expected = values;
    std::sort(expected.begin(), expected.end());
    quickSort(values.data(), values.data() + size, lessInt, 1);
    EXPECT_EQ(values, expected);
  }
}

}  // namespace
