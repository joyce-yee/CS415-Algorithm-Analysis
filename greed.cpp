#include "greed.hpp"
// Calculate value / weight ratio for each item
// Sort the array in descending order
// Pick items starting at the highest value


Item::Item()
    : itemNo(0),
      weight(1.0f),
      value(0.0f),
{}


Item::Item(size_t itemNo, float weight, float value) 
    : itemNo(itemNo), weight(weight), value(value) {
    if (weight <= 0) {
        throw std::invalid_argument("Item weight must be positive.");
    }
}

size_t Item::getItem() const {
    return itemNo;
}

float Item::getWeight() const {
    return weight;
}

float Item::getValue() const {
    return value;
}

float Item::getRatio() const {
    return value / weight;
}

GreedSort::GreedSort(const std::vector<Item> &items, float capacity) 
    : items(items), capacity(capacity) {
        if (capacity < 0) {
            throw std::invalid_argument("Capacity cannot be negative");
        }
    }

KnapSackSolution GreedSort::solve() {
    // Reset solution
    solution = {0.0f, {}, 0};

    // Sort array in descending order
    if (!items.empty()) {
        mergeSort(0, items.size() - 1);
    }

    float remainingCapacity = capacity;
    
    for (size_t i = 0; i < items.size(); i++) {
        solution.operations++;

        // Add highest value:weight ratio items until capacity is exceeded
        if(items[i].getWeight() <= remainingCapacity) {
            solution.itemsInSolution.push_back(items[i].getItem());
            remainingCapacity -= items[i].getWeight();
            solution.totalValue += items[i].getValue();
            solution.operations += 3;
        }
        else {
            break;
        }
    }

    return solution;
}

void GreedSort::mergeSort(size_t left, size_t right) {
    if (left >= right) return;

    size_t middle = left + (right - left) / 2;
    mergeSort(left, middle);
    mergeSort(middle + 1, right);
    merge(left, middle, right);
}

void GreedSort::merge(size_t left, size_t middle, size_t right) {
    // Source Geek for Geeks
    size_t n1 = middle - left + 1;
    size_t n2 = right - middle;

    std::vector<Item> L(n1), R(n2);
    for (size_t i = 0; i < n1; i++) {
        L[i] = items[left + i];
        solution.operations++;
    }
    for (size_t i = 0; i < n2; i++) {
        R[i] = items[middle + 1 + i];
        solution.operations++;
    }

    size_t i = 0, j = 0;
    size_t k = left;

    while (i < n1 && j < n2) {
        // Descending order
        solution.operations++;
        if (L[i].getRatio() >= R[j].getRatio()) {
            items[k] = L[i];
            i++;
        }
        else {
            items[k] = R[j];
            j++;
        }
        solution.operations++;
        k++;
    }

    while (i < n1) {
        items[k] = L[i];
        solution.operations++;
        i++;
        k++;
    }

    while (j < n2) {
        items[k] = R[j];
        solution.operations++;
        j++;
        k++;
    }
}

GreedHeap::GreedHeap(const std::vector<Item> &items, float capacity) 
    : items(items), size(items.size(), capacity(capacity)){
    if (capacity < 0) {
        throw std::invalid_argument("Capacity cannot be negative");
    }
}

KnapSackSolution GreedHeap::solve() {
    // Reset solution
    solution = {0.0f, {}, 0};
    // Actual number of items before removeMax augmented value
    size = items.size();
    buildHeap();
    float remainingCapacity = capacity;
    while(size > 0) {
        Item current = removeMax();

        solution.operations++;
        
        if (current.getWeight() <= remainingCapacity) {
            solution.itemsInSolution.push_back(current.getItem());
            solution.totalValue += current.getValue();
            remainingCapacity -= current.getWeight();

            solution.operations += 3;
        }
        else {
            break;
        }
    }

    return solution;
}

size_t GreedHeap::parent(size_t pos) {
    return (pos - 1) / 2;
}

size_t GreedHeap::leftChild(size_t pos) {
    return 2 * pos + 1;
}

size_t GreedHeap::rightChild(size_t pos) {
    return 2 * pos + 2;
}

bool GreedHeap::isLeaf(size_t pos) {
    return (size / 2 <= pos) && (pos < size);
}

void GreedHeap::siftDown(size_t pos) {
    if (pos >= size) {
        throw std::invalid_argument("Invalid heap position");
    }

    while (!isLeaf(pos)) {
        size_t child = leftChild(pos);
        // Choose child with larger ratio
        solution.operations++;
        if ((child + 1 < size) && 
        items[child + 1].getRatio() > items[child].getRatio()) {
            child++;
        }

        // Stop if parent is larger
        solution.operations++;
        if (items[child].getRatio() <= items[pos].getRatio()) {
            return;
        }

        swap(pos, child);
        pos = child;
    }
}

void GreedHeap::swap(size_t pos1, size_t pos2) {
    Item temp = items[pos1];
    items[pos1] = items[pos2];
    items[pos2] = temp;

    solution.operations += 3;
}

void GreedHeap::buildHeap() {
    if (size == 0) {
        return;
    }

    // Source OpenDSA
    for(int i = static_cast<int>(parent(size - 1)); i >= 0; i--) {
        siftDown(static_cast<size_t>(i));
    }
}

Item GreedHeap::removeMax() {
    if (size == 0) {
        throw std::invalid_argument("Cannot remove from an empty heap");
    }

    size--;

    if (size != 0) {
        swap(0, size);
        siftDown(0);
    }

    return items[size];
}
