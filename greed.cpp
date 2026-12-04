#include "greed.hpp"
// Calculate value / weight ratio for each item
// Sort the array in descending order
// Pick items starting at the highest value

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
    : items(items), capacity(capacity) {}

KnapSackSolution GreedSort::solve() {
    if (items.size() > 0) {
        mergeSort(0, items.size() - 1);
    }

    float remainingCapacity = capacity;
    float totalValue = 0;
    std::vector<int> itemsInSolution;
    
    for (int i = 0; i < items.size(); i++) {
        if(items[i].getWeight() <= remainingCapacity) {
            itemsInSolution.push_back(items[i].getItem());
            remainingCapacity -= items[i].getWeight();
            totalValue += items[i].getValue();
        }
        else {
            break;
        }
    }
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
    }
    for (int i = 0; i < n2; i++) {
        R[i] = items[middle + 1 + i];
    }

    int i = 0, j = 0;
    int k = left;

    while (i < n1 && j < n2) {
        // Descending order
        if (L[i].getRatio() >= R[j].getRatio()) {
            items[k] = L[i];
            i++;
        }
        else {
            items[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        items[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        items[k] = R[j];
        j++;
        k++;
    }
}
