#ifndef GREED_H
#define GREED_H

#include <cstddef>
#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>

struct KnapSackSolution {
    float totalValue;
    std::vector<size_t> itemsInSolution;
    size_t operations;
};

Item::Item()
    : itemNo(0),
      weight(1.0f),
      value(0.0f),
{}

class Item {
    public:
        Item(size_t itemNo, float weight, float value);

        size_t getItem() const;
        float getWeight() const;
        float getValue() const;
        float getRatio() const;

    private:
    size_t itemNo;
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

    // Source GeeksForGeeks
    void mergeSort(size_t left, size_t right);
    void merge(size_t left, size_t middle, size_t right);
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
class GreedHeap {       //Source OpenDSA
public:
    GreedHeap(const std::vector<Item>& items, float capacity);
    KnapSackSolution solve();

private:
    std::vector<Item> items;
    size_t size;
    float capacity;
    KnapSackSolution solution;

    size_t parent(size_t pos);
    size_t leftChild(size_t pos);
    size_t rightChild(size_t pos);
    bool isLeaf(size_t pos);

    void buildHeap();
    void siftDown(size_t pos);
    void swap(size_t pos1, size_t pos2);
    Item removeMax();
};



#endif
