#include <iostream>
#include "dynamic.hpp"
#include "greed.hpp"
#include <algorithm>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

bool readCapacity(const string& filename, int& capacity);
bool readValues(const string& filename, vector<int> &values);
// int dpMax(vector<vector<int>> &dp, const vector<int> &weights, const vector<int> &values, int capacity, int &operations);
// vector<int> backtrack(const vector<vector<int>> &dp, const vector<int> &weights, int capacity);
int main(int argc, char *argv[]){

    if(argc != 2){
        cerr << "Usage: " << argv[0] << " <test number>\n";
        return -1;
    }
    
    string fileNum = argv[1];
    if(fileNum.length() == 1) {
        fileNum = "0" + fileNum;
    }

    string filePrefix = "KnapsackTestData/p" + fileNum;
    int capacity;
    vector<int> weights, values;
    if (!readCapacity(filePrefix + "_c.txt", capacity)) {
        return 1;
    }

    if (!readValues(filePrefix + "_w.txt", weights)) {
        return 1;
    }

    if (!readValues(filePrefix + "_v.txt", values)) {
        return 1;
    }

    if (weights.size() != values.size()) {
        return 2;
    }

    

    cout << "File containing the capacity, weights, and values are: " 
         << filePrefix << "_c.txt, " 
         << filePrefix << "_w.txt, and " 
         << filePrefix << "_v.txt\n";
    cout << "Knapsack capacity = " << capacity
         << ". Total number of items = " << values.size() << endl;
         
         
ostringstream resultOutput;
streambuf* originalOutput = cout.rdbuf(resultOutput.rdbuf());

Traditional traditional(values,weights,capacity);
KnapsackResult traditionalResult =traditional.solve();
    cout << "(1a) Traditional Dynamic Programming Optimal value: " << traditionalResult.optimalVal << endl;
    cout << "(1a) Traditional Dynamic Programming Optimal subset: {";
for (int i = 0; i < traditionalResult.selectedItems.size(); i++) {
    cout << traditionalResult.selectedItems[i];
    if (i + 1 < traditionalResult.selectedItems.size()) {
        cout << ", ";
    }
}
    cout << "}\n";
    cout << "(1a) Traditional Dynamic Programming Total Basic Ops: " << traditionalResult.basicOperations << endl << endl;


MemoryBased memoryBased(values,weights,capacity);
KnapsackResult memoryResult =memoryBased.solve();
cout << "(1b) Memory-function Dynamic Programming Optimal value: " << memoryResult.optimalVal<< endl;
cout << "(1b) Memory-function Dynamic Programming Optimal subset: {";
for (int i = 0;i < memoryResult.selectedItems.size();i++) {
    cout << memoryResult.selectedItems[i];
    if (i + 1 <memoryResult.selectedItems.size()) {
        cout << ", ";
    }
}

cout << "}" << endl;

cout << "(1b) Memory-function Dynamic Programming Total Basic Ops: "<< memoryResult.basicOperations << endl << endl;

int bucketCount = 1000;
HashEfficient hashEfficient(values, weights, capacity, bucketCount);
    KnapsackResult hashResult = hashEfficient.solve();

    cout << "(1c) Space-efficient Dynamic Programming Optimal value: "<< hashResult.optimalVal << endl;

    cout << "(1c) Space-efficient Dynamic Programming Optimal subset: {";
    for (int i = 0; i < static_cast<int>(hashResult.selectedItems.size()); i++) {

        cout << hashResult.selectedItems[i];

        if (i + 1 <static_cast<int>(hashResult.selectedItems.size())) {
            cout << ", ";
        }
    }

    cout << "}" << endl;

    cout << "(1c) Space-efficient Dynamic Programming Total Basic Ops: "<< hashResult.basicOperations<< endl;

    cout << "(1c) Space-efficient Dynamic Programming Space Taken: "<< hashEfficient.spaceTaken()<< endl << endl;

vector<Item> items;

for( int i = 0; i < static_cast<int>(values.size()); i++){

    items.emplace_back( i + 1, static_cast<float>(weights[i]), static_cast<float>(values[i])); //add new element to back of list
}

GreedSort GreedSort(items, static_cast<float>(capacity));
KnapSackSolution sortResult = GreedSort.solve();


cout << "(2a) Greedy Approach Optimal value: " << sortResult.totalValue << endl;
cout << "(2a) Greedy Approach Optimal subset: {";

    for (int i = 0; i < static_cast<int>(sortResult.itemsInSolution.size()); i++) {
        cout << sortResult.itemsInSolution[i];

        if (i + 1 < static_cast<int>(sortResult.itemsInSolution.size())) {
            cout << ", ";
        }
    }

    cout << "}" << endl;
    cout << "(2a) Greedy Approach Total Basic Ops: " << sortResult.operations << endl << endl;

GreedHeap greedHeap( items, static_cast<float>(capacity));
KnapSackSolution heapResult = greedHeap.solve();

cout << "(2b) Heap-based Greedy Approach Optimal value: " << heapResult.totalValue << endl;
cout << "(2b) Heap-based Greedy Approach Optimal subset: {";

for (int i = 0; i < static_cast<int>(heapResult.itemsInSolution.size()); i++) {
    cout << heapResult.itemsInSolution[i];

    if (i + 1 <static_cast<int>(heapResult.itemsInSolution.size())) {
        cout << ", ";
    }
}

cout << "}" << endl;

cout << "(2b) Heap-based Greedy Approach Total Basic Ops: " << heapResult.operations << endl << endl;

cout.rdbuf(originalCout);
string outputFilename = filePrefix + "_o.txt";

ofstream outputFile(outputFilename);

    if (!outputFile.is_open()) {
        cerr << "Could not create output file: " << outputFilename << endl;
        return 1;
    }

outputFile << resultOutput.str();
outputFile.close();
cout << resultOutput.str();

return 0;

}


bool readCapacity(const string &filename, int &capacity) {
    ifstream cap;
    cap.open(filename);
    // Opened properly
    if (!cap.is_open()) {
        cerr << "Could not open file " << filename << endl;
        return false;
    }

    cap >> capacity;

    // Read properly
    if(!cap) {
        cerr << "Could not read capacity from file " << filename << endl;
        return false;
    }
    return true;
}

bool readValues(const string &filename, vector<int> &values) {
    values.clear();

    ifstream file;
    file.open(filename);
    if (!file.is_open()) {
        cerr << "Could not open file " << filename << endl;
        return false;
    }

    int temp;
    while (file >> temp) {
        values.push_back(temp);
    }
    return file.eof();
}

// int dpMax(vector<vector<int>> &dp, const vector<int> &weights, const vector<int> &values, int capacity, int & operations) {
//     int dimension = dp.size();
//     operations = 0;

//     for (int item = 1; item < dimension; item++) {
//         for (int curCapacity = 1; curCapacity <= capacity; curCapacity++) {
//             // Object exceeds knapsack capacity; item is 1 idx while weight & value is 0 idx
//             if (weights[item - 1] > curCapacity) {
//                 dp[item][curCapacity] = dp[item - 1][curCapacity];
//             }
//             else {
//                 // Compare current value + max value with remaining capacity to max value without item
//                 dp[item][curCapacity] = max(values[item - 1] + dp[item - 1][curCapacity - weights[item - 1]],
//                                             dp[item - 1][curCapacity]);
//                 operations++;
//             }
//         }
//     }
//     return dp[dimension - 1][capacity];
// }

// vector<int> backtrack(const vector<vector<int>> &dp, const vector<int> &weights, int capacity){
//     int dimension = dp.size();
//     int curCapacity = capacity;
//     vector<int> bestItems;
    
//     for (int i = dimension - 1; i > 0 && curCapacity > 0;) {
//         // Object not taken
//         if (dp[i][curCapacity] == dp[i - 1][curCapacity]) {
//             i--;
//         }
//         else {
//             curCapacity -= weights[i - 1];
//             bestItems.push_back(i);
//             i--;
//         }

//     }

//     int noItems = bestItems.size();
//     for (int i = 0; i < bestItems.size() / 2; i++) {
//         swap(bestItems[i], bestItems[noItems - i - 1]);
//     }
//     return bestItems;
// }
