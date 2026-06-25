#include "sorting_algorithms.h"
#include <algorithm>
#include <chrono>
#include <vector>

using Clock = std::chrono::high_resolution_clock;

void bubble_sort(std::vector<int>& data, Metrics& m) {
    int n = data.size();
    auto start = Clock::now();

    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - i - 1; ++j) {
            m.comparisons++; 
            if (data[j] > data[j + 1]) {
                std::swap(data[j], data[j + 1]);
                m.swaps++; 
            }
        }
    }
    m.time_ms = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

void selection_sort(std::vector<int>& data, Metrics& m) {
    int n = data.size();
    auto start = Clock::now();

    for (int i = 0; i < n - 1; ++i) {
        int min_idx = i;
        for (int j = i + 1; j < n; ++j) {
            m.comparisons++;
            if (data[j] < data[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            std::swap(data[i], data[min_idx]);
            m.swaps++;
        }
    }

    m.time_ms = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

void insertion_sort(std::vector<int>& data, Metrics& m) {
    int n = data.size();
    auto start = Clock::now();

    for (int i = 1; i < n; ++i) {
        int key = data[i];
        int j = i - 1;
        while (j >= 0) {
            m.comparisons++; 
            if (data[j] > key) {
                data[j + 1] = data[j];
                m.shifts++; 
                j--;
            } else {
                break;
            }
        }
        data[j + 1] = key;
    }

    m.time_ms = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

void merge_helper(std::vector<int>& data, int left, int right, Metrics& m) {
    if (left >= right) return;

    m.recursive_calls++; 
    int mid = left + (right - left) / 2;
    merge_helper(data, left, mid, m);
    merge_helper(data, mid + 1, right, m);

    int n1 = mid - left + 1;
    int n2 = right - mid;

    std::vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = data[left + i];
    for (int j = 0; j < n2; j++) R[j] = data[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        m.comparisons++;
        if (L[i] <= R[j]) {
            data[k] = L[i];
            i++;
        } else {
            data[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        data[k] = L[i];
        i++; k++;
    }
    while (j < n2) {
        data[k] = R[j];
        j++; k++;
    }
}

void merge_sort(std::vector<int>& data, Metrics& m) {
    auto start = Clock::now();

    if (!data.empty()) {
        merge_helper(data, 0, data.size() - 1, m);
    }

    m.time_ms = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

int partition(std::vector<int>& data, int low, int high, Metrics& m) {
    int pivot = data[high];
    int i = (low - 1);

    for (int j = low; j < high; j++) {
        m.comparisons++;
        if (data[j] < pivot) {
            i++;
            std::swap(data[i], data[j]);
            m.swaps++;
        }
    }
    std::swap(data[i + 1], data[high]);
    m.swaps++;
    return (i + 1);
}

void quick_helper(std::vector<int>& data, int low, int high, Metrics& m) {
    if (low < high) {
        m.recursive_calls++; 
        int pi = partition(data, low, high, m);

        quick_helper(data, low, pi - 1, m);
        quick_helper(data, pi + 1, high, m);
    }
}

void quick_sort(std::vector<int>& data, Metrics& m) {
    auto start = Clock::now();

    if (!data.empty()) {
        quick_helper(data, 0, data.size() - 1, m);
    }

    m.time_ms = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

void counting_sort_for_radix(std::vector<int>& data, int exp, Metrics& m) {
    int n = data.size();
    std::vector<int> output(n);
    int count[10] = {0};

    for (int i = 0; i < n; i++) {
        count[(data[i] / exp) % 10]++;
        m.array_accesses++; 
    }

    for (int i = 1; i < 10; i++) {
        count[i] += count[i - 1];
    }

    for (int i = n - 1; i >= 0; i--) {
        output[count[(data[i] / exp) % 10] - 1] = data[i];
        count[(data[i] / exp) % 10]--;
        m.array_accesses += 2;
    }

    for (int i = 0; i < n; i++) {
        data[i] = output[i];
        m.array_accesses++; 
    }
}

void radix_sort(std::vector<int>& data, Metrics& m) {
    if (data.empty()) return;
    auto start = Clock::now();

    int max_val = data[0];
    m.array_accesses++;
    for (size_t i = 1; i < data.size(); i++) {
        m.array_accesses++;
        if (data[i] > max_val) {
            max_val = data[i];
        }
    }
    
    for (int exp = 1; max_val / exp > 0; exp *= 10) {
        counting_sort_for_radix(data, exp, m);
    }

    m.time_ms = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}