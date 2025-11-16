#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <chrono>
#include <random>
#include <algorithm>
#include <cmath>

class ArrayGenerator {
private:
    std::mt19937 gen;
public:
    ArrayGenerator() : gen(std::random_device()()) {}
    std::vector<int> generateRandom(int size, int min_val = 0, int max_val = 10000) {
        std::vector<int> arr(size);
        std::uniform_int_distribution<> dis(min_val, max_val);
        for (int i = 0; i < size; ++i) arr[i] = dis(gen);
        return arr;
    }
    std::vector<int> generateReversed(int size) {
        std::vector<int> arr(size);
        for (int i = 0; i < size; ++i) arr[i] = size - i;
        return arr;
    }
    std::vector<int> generateAlmostSorted(int size) {
        std::vector<int> arr(size);
        for (int i = 0; i < size; ++i) arr[i] = i;
        int swaps = size * 0.01;
        std::uniform_int_distribution<> dis(0, size - 1);
        for (int i = 0; i < swaps; ++i) std::swap(arr[dis(gen)], arr[dis(gen)]);
        return arr;
    }
};


namespace Sorters {
    void insertionSort(std::vector<int>& a, int left, int right);
    void heapSort(std::vector<int>& arr, int left, int right);
    int partition(std::vector<int>& arr, int left, int right);

    void standardQuickSort(std::vector<int>& arr, int left, int right) {
        if (left < right) {
            int pivot_pos = partition(arr, left, right);
            standardQuickSort(arr, left, pivot_pos - 1);
            standardQuickSort(arr, pivot_pos + 1, right);
        }
    }
    void standardQuickSortWrapper(std::vector<int>& arr) {
        if (arr.empty()) return;
        standardQuickSort(arr, 0, arr.size() - 1);
    }

    void introsortUtil(std::vector<int>& arr, int left, int right, int depthLimit) {
        int size = right - left + 1;
        if (size < 16) {
            insertionSort(arr, left, right);
            return;
        }
        if (depthLimit == 0) {
            heapSort(arr, left, right);
            return;
        }
        if (left < right) {
            int pivot_pos = partition(arr, left, right);
            introsortUtil(arr, left, pivot_pos - 1, depthLimit - 1);
            introsortUtil(arr, pivot_pos + 1, right, depthLimit - 1);
        }
    }
    void introsortWrapper(std::vector<int>& arr) {
        if (arr.empty()) return;
        int depthLimit = 2 * log2(arr.size());
        introsortUtil(arr, 0, arr.size() - 1, depthLimit);
    }

    void insertionSort(std::vector<int>& a, int left, int right) {
        for (int i = left + 1; i <= right; ++i) {
            int key = a[i];
            int j = i - 1;
            while (j >= left && a[j] > key) { a[j + 1] = a[j]; j--; }
            a[j + 1] = key;
        }
    }

    void heapify(std::vector<int>& arr, int n, int i, int begin_idx) {
        int largest = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && arr[begin_idx + l] > arr[begin_idx + largest]) largest = l;
        if (r < n && arr[begin_idx + r] > arr[begin_idx + largest]) largest = r;
        if (largest != i) {
            std::swap(arr[begin_idx + i], arr[begin_idx + largest]);
            heapify(arr, n, largest, begin_idx);
        }
    }
    void heapSort(std::vector<int>& arr, int left, int right) {
        int n = right - left + 1;
        for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i, left);
        for (int i = n - 1; i > 0; i--) {
            std::swap(arr[left], arr[left + i]);
            heapify(arr, i, 0, left);
        }
    }

    int partition(std::vector<int>& arr, int left, int right) {
        static std::mt19937 gen(std::random_device{}());
        std::uniform_int_distribution<int> dist(left, right);
        int pivot_index = dist(gen);
        std::swap(arr[pivot_index], arr[right]);
        int pivot_value = arr[right];
        int i = left - 1;
        for (int j = left; j < right; ++j) {
            if (arr[j] < pivot_value) {
                i++;
                std::swap(arr[i], arr[j]);
            }
        }
        std::swap(arr[i + 1], arr[right]);
        return i + 1;
    }
}

class SortTester {
private:
    std::ofstream& outFile;
    ArrayGenerator generator;

public:
    SortTester(std::ofstream& out) : outFile(out) {}

    void runExperiments() {
        for (int size = 500; size <= 100000; size += 1000) {
            std::cout << "Testing size: " << size << std::endl;

            auto randomArr = generator.generateRandom(size);
            auto reversedArr = generator.generateReversed(size);
            auto almostSortedArr = generator.generateAlmostSorted(size);

            testAndRecord("QuickSort", "Random", size, randomArr);
            testAndRecord("Introsort", "Random", size, randomArr);

            testAndRecord("QuickSort", "Reversed", size, reversedArr);
            testAndRecord("Introsort", "Reversed", size, reversedArr);

            testAndRecord("QuickSort", "AlmostSorted", size, almostSortedArr);
            testAndRecord("Introsort", "AlmostSorted", size, almostSortedArr);
        }
    }

private:
    void testAndRecord(const std::string& sortType, const std::string& dataType, int size, const std::vector<int>& originalArr) {
        std::vector<int> arrCopy = originalArr;

        auto start = std::chrono::high_resolution_clock::now();
        if (sortType == "QuickSort") {
            Sorters::standardQuickSortWrapper(arrCopy);
        } else {
            Sorters::introsortWrapper(arrCopy);
        }
        auto end = std::chrono::high_resolution_clock::now();

        long long time_us = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        outFile << sortType << "," << dataType << "," << size << "," << time_us << "\n";
    }
};


int main() {
    std::ofstream outFile("introsort_results.csv");
    outFile << "SortType,DataType,Size,Time_us\n";

    SortTester tester(outFile);
    tester.runExperiments();

    outFile.close();
    std::cout << "end" << std::endl;
    return 0;
}