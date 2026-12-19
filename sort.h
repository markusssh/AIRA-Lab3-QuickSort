#ifndef SORT_H_
#define SORT_H_

#include <utility>

constexpr int kInsertionSortThreshold = 28;

template <typename T>
void swapValues(T& a, T& b) {
  T temp(std::move(a));
  a = std::move(b);
  b = std::move(temp);
}

template <typename T, typename Compare>
void insertionSort(T* first, T* last, Compare comp) {
  if (last - first < 2) {
    return;
  }
  for (T* i = first + 1; i < last; ++i) {
    T value(std::move(*i));
    T* j = i;
    while (j > first && comp(value, *(j - 1))) {
      *j = std::move(*(j - 1));
      --j;
    }
    *j = std::move(value);
  }
}

template <typename T, typename Compare>
T* hoarePartition(T* first, T* last, Compare comp) {
  T* middle = first + (last - first - 1) / 2;
  T* back = last - 1;
  if (comp(*middle, *first)) {
    swapValues(*middle, *first);
  }
  if (comp(*back, *first)) {
    swapValues(*back, *first);
  }
  if (comp(*back, *middle)) {
    swapValues(*back, *middle);
  }
  T pivot(*middle);

  T* left = first;
  T* right = back;
  while (true) {
    while (comp(*left, pivot)) {
      ++left;
    }
    while (comp(pivot, *right)) {
      --right;
    }
    if (left >= right) {
      return right + 1;
    }
    swapValues(*left, *right);
    ++left;
    --right;
  }
}

template <typename T, typename Compare>
void quickSort(T* first, T* last, Compare comp, int threshold) {
  while (last - first > threshold) {
    T* boundary = hoarePartition(first, last, comp);
    if (boundary - first < last - boundary) {
      quickSort(first, boundary, comp, threshold);
      first = boundary;
    } else {
      quickSort(boundary, last, comp, threshold);
      last = boundary;
    }
  }
  insertionSort(first, last, comp);
}

template <typename T, typename Compare>
void sort(T* first, T* last, Compare comp) {
  quickSort(first, last, comp, kInsertionSortThreshold);
}

#endif  // SORT_H_
