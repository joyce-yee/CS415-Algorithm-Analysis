#include "dynamic.hpp"
#include <algorithm>
#include <stdexcept>


Traditional::Traditional(const vector<int>& values, const vector<int>& weights, int capacity):
                        values_(values), weights_(weights), capacity_(capacity), 
                        itemCount_(static_cast<int>(values.size())), table_(itemCount_ + 1, vector<int>(capacity_ + 1, 0)), basicOperations_(0)
{

    if(values_.size() != weights_.size()) { 
        throw std::invalid_argument("values and weights must have same size");
    }
    if (capacity_ < 0) {
        throw std::invalid_argument("Capacity cant be negative");
    }

}

MemoryBased::MemoryBased(const vector<int>& values, const vector<int>& weights, int capacity):
                        values_(values), weights_(weights), capacity_(capacity), 
                        itemCount_(static_cast<int>(values.size())), table_(itemCount_ + 1, vector<int>(capacity_ + 1, -1)), basicOperations_(0)
{

    if(values_.size() != weights_.size()) { 
        throw std::invalid_argument("values and weights must have same size");
    }
    if (capacity_ < 0) {
        throw std::invalid_argument("Capacity cant be negative");
    }

    for(int j = 0; j <= capacity_; j++){
        table_[0][j] = 0;
    }
    for(int i =0; i <= itemCount_; i++){
        table_[i][0] = 0;
    }
}

HashEfficient::HashEfficient(const vector<int>& values, const vector<int>& weights, int capacity, int bucketCount):
                        values_(values), weights_(weights), capacity_(capacity), bucketCount_(bucketCount),
                        itemCount_(static_cast<int>(values.size())), table_(bucketCount_, nullptr), basicOperations_(0)
{

    if(values_.size() != weights_.size()) { 
        throw std::invalid_argument("values and weights must have same size");
    }
    if (capacity_ < 0) {
        throw std::invalid_argument("Capacity cant be negative");
    }

    if(bucketCount_ <= 0){
        throw std::invalid_argument("Bucket count must be positive");
    }
}

HashEfficient::~HashEfficient(){
    for (HashEntry* bucket : table_) {
        HashEntry* current = bucket;

        while (current != nullptr) {
            HashEntry* next = current->next;
            delete current;
            current = next;
        }
    }
}

KnapsackResult Traditional::solve(){
    basicOperations_ = 0;

    for (int item = 1; item <= itemCount_; item++) {
        for (int currentCapacity = 1; currentCapacity <= capacity_; currentCapacity++) {
            basicOperations_++;

            if (weights_[item - 1] > currentCapacity) {
                table_[item][currentCapacity] = table_[item - 1][currentCapacity];
            } else {
                int withoutItem = table_[item - 1][currentCapacity];

                int withItem =
                    values_[item - 1] + table_[item - 1][currentCapacity - weights_[item - 1]];
                    basicOperations_++;
                    table_[item][currentCapacity] = std::max(withoutItem, withItem);
                }
            }
        }
    KnapsackResult result;
    result.optimalVal = table_[itemCount_][capacity_];
    result.selectedItems = reconstructItems();
    result.basicOperations = basicOperations_;
    return result;
}


vector<int> Traditional::reconstructItems() const {
    vector<int> selectedItems;
    int currentCapacity = capacity_;

    for(int item = itemCount_; item >= 1; item--){
        if(table_[item][currentCapacity] != table_[item - 1][currentCapacity]){
            selectedItems.push_back(item);
            currentCapacity -= weights_[item - 1];
        }
    }
    reverse(selectedItems.begin(), selectedItems.end());
    return selectedItems;
}

int MemoryBased::calculate( int item, int remainingCapacity){
    basicOperations_++;

    if(item == 0 || remainingCapacity == 0){
        return 0;
    }
    if(table_[item][remainingCapacity] != -1){
        return table_[item][remainingCapacity];
    }
    if (weights_[item - 1] > remainingCapacity) {
        table_[item][remainingCapacity] = calculate(item - 1, remainingCapacity);
    } else {
        int withoutItem = calculate(item - 1, remainingCapacity);

        int withItem = values_[item - 1] + calculate( item - 1, remainingCapacity - weights_[item - 1]);
        basicOperations_++;

        table_[item][remainingCapacity] = std::max(withoutItem, withItem);
    }

    return table_[item][remainingCapacity];
}


KnapsackResult MemoryBased::solve(){
    basicOperations_ = 0;
    calculate(itemCount_, capacity_);
    KnapsackResult result;
    result.optimalVal = table_[itemCount_][capacity_];
    result.selectedItems = reconstructItems();
    result.basicOperations = basicOperations_;
    return result;
}

vector<int> MemoryBased::reconstructItems(){
    vector<int> selectedItems;
    int currentCapacity = capacity_;
    for (int item = itemCount_; item >= 1; item--) {
        calculate(item, currentCapacity);
        calculate(item - 1, currentCapacity);

        if (table_[item][currentCapacity] != table_[item - 1][currentCapacity]) {
            selectedItems.push_back(item);
            currentCapacity -= weights_[item - 1];
        }
    }
    reverse(selectedItems.begin(), selectedItems.end());
    return selectedItems;
}


int HashEfficient::hashFunction( int item, int remainingCapacity) const {

    long long key = static_cast<long long>(item - 1) * capacity_ + remainingCapacity;

    return static_cast<int>(key % bucketCount_);
}

HashEntry* HashEfficient::find(int item, int remainingCapacity) const {

    int bucket = hashFunction(item, remainingCapacity);
    HashEntry* current = table_[bucket];

    while(current != nullptr){
        basicOperations_++;

        if(current->item == item && current->remainingCapacity == remainingCapacity){
            return current;
        }

        current = current->next;
    }
    return nullptr;
}

void HashEfficient::insert(int item, int remainingCapacity, int value){
    int bucket = hashFunction(item, remainingCapacity);

    HashEntry* entry = new HashEntry{item, remainingCapacity, value, table_[bucket]};
    table_[bucket] = entry;
    basicOperations_++;
}


int HashEfficient::calculate(int item, int remainingCapacity){
    basicOperations_++;
    if (item == 0 || remainingCapacity == 0) {
        return 0;
    }
    HashEntry* stored = find(item, remainingCapacity);

    if (stored != nullptr) {
        return stored->value;
    }

    int result;

    if (weights_[item - 1] > remainingCapacity) {
        result = calculate(item - 1, remainingCapacity);
    }else {
        int withoutItem = calculate(item - 1, remainingCapacity);

        int withItem = values_[item - 1] +calculate(item - 1,remainingCapacity - weights_[item - 1]);

        basicOperations_++;
        result = std::max(withoutItem, withItem);
    }

    insert(item, remainingCapacity, result);
    return result;
}

KnapsackResult HashEfficient::solve(){

    basicOperations_ = 0;
    int optimalValue = calculate(itemCount_, capacity_);

    KnapsackResult result;
    result.optimalValue = optimalVal;
    result.selectedItems = reconstructItems();
    result.basicOperations = basicOperations_;
    return result;
}

vector<int> HashEfficient::reconstructItems(){
    vector<int> selectedItems;
    int currentCapacity = capacity_;

    for (int item = itemCount_; item >= 1; item--) {
        int currentValue =calculate(item, currentCapacity);
        int previousValue =calculate(item - 1, currentCapacity);

        if (currentValue != previousValue) {
            selectedItems.push_back(item);
            currentCapacity -= weights_[item - 1];
        }
    }
    reverse(selectedItems.begin(), selectedItems.end());
    return selectedItems;
}

int HashEfficient::spaceTaken() const{
    return bucketCount_;
}
