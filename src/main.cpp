#include "project/heap.h"

#include <iostream>
#include <vector>

namespace {

void printValues(const char* label, const std::vector<int>& values) {
    std::cout << label;
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

}  // namespace

int main() {
    MaxHeap heap({4, 10, 3, 5, 1, 7, 8, 2});

    std::cout << "Size: " << heap.size() << '\n';
    std::cout << "Top: " << heap.top() << '\n';
    printValues("Heap array: ", heap.toVector());

    heap.push(12);
    std::cout << "Top after push(12): " << heap.top() << '\n';

    printValues("Heap sort: ", heap.heapSort());

    std::cout << "Popped: " << heap.pop() << '\n';
    std::cout << "New top: " << heap.top() << '\n';
    std::cout << "Contains 7? " << (heap.contains(7) ? "yes" : "no") << '\n';

    return 0;
}