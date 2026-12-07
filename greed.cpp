#include "greed.hpp"
// Calculate value / weight ratio for each item
// Sort the array in descending order
// Pick items starting at the highest value

Item::Item()
    : itemNo(-1), weight(1.0f), value(0.0f){}

Item::Item(int itemNo, float weight, float value) 
    : itemNo(itemNo), weight(weight), value(value) {
    if (weight <= 0) {
        throw std::invalid_argument("Item weight must be positive.");
    }
}

int Item::getItem() const {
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

void GreedSort::mergeSort(int left, int right) {
    if (left >= right) return;

    int middle = left + (right - left) / 2;
    mergeSort(left, middle);
    mergeSort(middle + 1, right);
    merge(left, middle, right);
}

void GreedSort::merge(int left, int middle, int right) {
    // Source Geek for Geeks
    int n1 = middle - left + 1;
    int n2 = right - middle;

    std::vector<Item> L(n1), R(n2);
    for (int i = 0; i < n1; i++) {
        L[i] = items[left + i];
        solution.operations++;
    }
    for (int i = 0; i < n2; i++) {
        R[i] = items[middle + 1 + i];
        solution.operations++;
    }

    int i = 0, j = 0;
    int k = left;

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
