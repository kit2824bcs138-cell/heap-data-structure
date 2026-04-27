#include <iostream>
using namespace std;

class MinHeap {
    int *arr;
    int capacity;
    int size;

public:
    MinHeap(int cap) {
        capacity = cap;
        size = 0;
        arr = new int[cap];
    }

    int parent(int i) { return (i - 1) / 2; }
    int left(int i) { return (2 * i + 1); }
    int right(int i) { return (2 * i + 2); }

    void insert(int key) {
        if (size == capacity) {
            cout << "Heap Overflow\n";
            return;
        }

        size++;
        int i = size - 1;
        arr[i] = key;

        // Fix the min heap property
        while (i != 0 && arr[parent(i)] > arr[i]) {
            swap(arr[i], arr[parent(i)]);
            i = parent(i);
        }
    }

    void heapify(int i) {
        int l = left(i);
        int r = right(i);
        int smallest = i;

        if (l < size && arr[l] < arr[smallest])
            smallest = l;

        if (r < size && arr[r] < arr[smallest])
            smallest = r;

        if (smallest != i) {
            swap(arr[i], arr[smallest]);
            heapify(smallest);
        }
    }

    int extractMin() {
        if (size <= 0) return -1;

        if (size == 1) {
            size--;
            return arr[0];
        }

        int root = arr[0];
        arr[0] = arr[size - 1];
        size--;
        heapify(0);

        return root;
    }

    void display() {
        for (int i = 0; i < size; i++)
            cout << arr[i] << " ";
        cout << endl;
    }
};

int main() {
    MinHeap h(20);

    h.insert(10);
    h.insert(20);
    h.insert(5);
    h.insert(6);
    h.insert(1);

    cout << "Heap elements: ";
    h.display();

    cout << "Extracted Min: " << h.extractMin() << endl;

    cout << "Heap after extraction: ";
    h.display();

    return 0;
}
