#ifndef GREED_H
#define GREED_H

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>

struct KnapSackSolution {
    float totalValue;
    std::vector<int> itemsInSolution;
    size_t operations;
};

class Item {
    public:
        Item();
        Item(int itemNo, float weight, float value);

        int getItem() const;
        float getWeight() const;
        float getValue() const;
        float getRatio() const;

    private:
    int itemNo;
    float weight, value;
};


//arrange items in decending order of value-weight ratio,
// select item in that order till out of sapce
class GreedSort {
public: 
    GreedSort(const std::vector<Item>& items, float capacity);
    KnapSackSolution solve();

private:
    std::vector<Item> items;
    float capacity;
    KnapSackSolution solution;
    void mergeSort(int left, int right);
    void merge(int left, int middle, int right);
};

/*
Implement the greedy algorithm based on a max-heap that supports the operation deletemax.
The idea is to use the O(n)
algorithm (bottom-up approach) to build the heap
containing the n keys (vi/wi for i = 1, 2, ..., n), then perform a series of deletemax.


If the number of objects that are selected by the greedy algorithm is k, then the total
complexity is O(n + klogn), which could be better than O(nlogn)
in some cases (the complexity of the best sorting algorithm).

*/
class GreedHeap {
public:

private:



};



#endif
