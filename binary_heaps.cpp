#include <iostream>
#include <vector>
#include <stdexcept>
#include <utility>
using namespace std;

// Part 5: MaxHeap class using a vector
class MaxHeap {
private:
    vector<int> heap;

    // Part 6: Index functions
    int parentIndex(int index) const { return (index - 1) / 2; }
    int leftChildIndex(int index) const { return 2 * index + 1; }
    int rightChildIndex(int index) const { return 2 * index + 2; }

    // Part 7: Move a new value up until the heap is fixed
    void trickleUp(int index) {
        while (index > 0) {
            int parent = parentIndex(index);
            if (heap[index] <= heap[parent]) break;
            swap(heap[index], heap[parent]);
            index = parent;
        }
    }

    // Part 10: Move a value down by comparing it with the larger child
    void trickleDown(int index) {
        while (leftChildIndex(index) < size()) {
            int left = leftChildIndex(index);
            int right = rightChildIndex(index);
            int larger = left;
            if (right < size() && heap[right] > heap[left]) larger = right;
            if (heap[index] >= heap[larger]) break;
            swap(heap[index], heap[larger]);
            index = larger;
        }
    }

public:
    bool empty() const { return heap.empty(); }
    int size() const { return static_cast<int>(heap.size()); }

    // Part 8: Largest value is always at index 0
    int maximum() const {
        if (empty()) throw out_of_range("Cannot read maximum from an empty heap");
        return heap[0];
    }

    void insert(int value) {
        heap.push_back(value);
        trickleUp(size() - 1);
    }

    // Part 9: Remove the largest value and repair the heap
    bool removeMax() {
        if (empty()) return false;
        if (size() == 1) {
            heap.pop_back();
            return true;
        }
        heap[0] = heap.back();
        heap.pop_back();
        trickleDown(0);
        return true;
    }

    void display() const {
        cout << "[";
        for (int i = 0; i < size(); i++) {
            cout << heap[i];
            if (i + 1 < size()) cout << ", ";
        }
        cout << "]\n";
    }
};

// Part 13: Test the heap and important edge cases
int main() {
    MaxHeap heap;
    cout << "Starting with an empty heap: "; heap.display();
    cout << "Empty? " << (heap.empty() ? "yes" : "no") << "\n";
    cout << "Try removing from empty heap: " << (heap.removeMax() ? "removed" : "nothing to remove") << "\n";
    try {
        cout << heap.maximum() << "\n";
    } catch (const out_of_range& error) {
        cout << "Empty maximum check: " << error.what() << "\n";
    }

    cout << "\nInsert 90 into empty heap: ";
    heap.insert(90); heap.display();
    cout << "Remove the only value: " << (heap.removeMax() ? "removed" : "failed") << "\n";
    heap.display();

    cout << "\nInsert values for trickle-up test:\n";
    for (int value : {90, 70, 80, 20, 40, 60, 50}) {
        heap.insert(value);
        cout << "Insert " << value << ": "; heap.display();
    }
    cout << "Insert 85 (moves up more than once): ";
    heap.insert(85); heap.display();
    cout << "Maximum: " << heap.maximum() << "\n";
    cout << "Remove maximum: "; heap.removeMax(); heap.display();

    cout << "\nSeparate trickle-down test:\n";
    MaxHeap downTest;
    for (int value : {100, 88, 75, 60, 70, 40, 50, 20, 30}) downTest.insert(value);
    cout << "Before: "; downTest.display();
    downTest.removeMax();
    cout << "After removing 100: "; downTest.display();

    cout << "\nRemove all remaining values from downTest:\n";
    while (!downTest.empty()) {
        cout << "Removing " << downTest.maximum() << " -> ";
        downTest.removeMax(); downTest.display();
    }
    cout << "Try removing again: " << (downTest.removeMax() ? "removed" : "nothing to remove") << "\n";
    return 0;
}
