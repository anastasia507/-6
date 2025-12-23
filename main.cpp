#include <iostream>
#include <algorithm>
#include <vector>
#include <cmath>
#include <stdexcept>
using namespace std;

class DynamicArray {
private:
    int* data;
    int size;

public:
    DynamicArray(int arrSize) {
        size = arrSize;
        data = new int[size]();
    }

    DynamicArray(const DynamicArray& other) : size(other.size), data(new int[other.size]) {
        copy(other.data, other.data + other.size, data);
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new int[size];
            copy(other.data, other.data + other.size, data);
        }
        return *this;
    }

    ~DynamicArray() {
        delete[] data;
    }

    void setValue(int index, int value) {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of bounds");
        }
        if (value < -100 || value > 100) {
            throw invalid_argument("Value must be between -100 and 100");
        }
        data[index] = value;
    }

    int getValue(int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("Index out of bounds");
        }
        return data[index];
    }

    void print() const {
        cout << "Array [size: " << size << "]: ";
        for (int i = 0; i < size; i++) {
            cout << data[i];
            if (i < size - 1) cout << ", ";
        }
        cout << endl;
    }

    void addValue(int value) {
        if (value < -100 || value > 100) {
            throw invalid_argument("Value must be between -100 and 100");
        }
        int* newData = new int[size + 1];
        copy(data, data + size, newData);
        newData[size] = value;
        delete[] data;
        data = newData;
        size++;
    }

    DynamicArray add(const DynamicArray& other) const {
        int maxSize = max(size, other.size);
        DynamicArray result(maxSize);

        for (int i = 0; i < maxSize; i++) {
            int val1 = (i < size) ? data[i] : 0;
            int val2 = (i < other.size) ? other.data[i] : 0;
            result.data[i] = val1 + val2;
        }
        return result;
    }

    DynamicArray subtract(const DynamicArray& other) const {
        int maxSize = max(size, other.size);
        DynamicArray result(maxSize);

        for (int i = 0; i < maxSize; i++) {
            int val1 = (i < size) ? data[i] : 0;
            int val2 = (i < other.size) ? other.data[i] : 0;
            result.data[i] = val1 - val2;
        }
        return result;
    }

    int getSize() const {
        return size;
    }

    int* getData() const {
        return data;
    }
};

class EnhancedDynamicArray : public DynamicArray {
public:
    EnhancedDynamicArray(int size) : DynamicArray(size) {}
    EnhancedDynamicArray(const DynamicArray& other) : DynamicArray(other) {}

    double calculateAverage() const {
        if (getSize() == 0) {
            throw runtime_error("Array is empty");
        }

        int sum = 0;
        for (int i = 0; i < getSize(); i++) {
            sum += getValue(i);
        }
        return static_cast<double>(sum) / getSize();
    }

    double calculateMedian() {
        if (getSize() == 0) {
            throw runtime_error("Array is empty");
        }

        vector<int> sortedData;
        for (int i = 0; i < getSize(); i++) {
            sortedData.push_back(getValue(i));
        }

        sort(sortedData.begin(), sortedData.end());
        int n = sortedData.size();

        if (n % 2 == 1) {
            return sortedData[n / 2];
        } else {
            int mid1 = sortedData[n / 2 - 1];
            int mid2 = sortedData[n / 2];
            return (mid1 + mid2) / 2.0;
        }
    }

    int getMinValue() const {
        if (getSize() == 0) {
            throw runtime_error("Array is empty");
        }

        int minVal = getValue(0);
        for (int i = 1; i < getSize(); i++) {
            int current = getValue(i);
            if (current < minVal) {
                minVal = current;
            }
        }
        return minVal;
    }

    int getMaxValue() const {
        if (getSize() == 0) {
            throw runtime_error("Array is empty");
        }

        int maxVal = getValue(0);
        for (int i = 1; i < getSize(); i++) {
            int current = getValue(i);
            if (current > maxVal) {
                maxVal = current;
            }
        }
        return maxVal;
    }

    void printStatistics() {
        cout << "Array Statistics" << endl;
        print();
        cout << "Average value: " << calculateAverage() << endl;
        cout << "Median value: " << calculateMedian() << endl;
        cout << "Minimum element: " << getMinValue() << endl;
        cout << "Maximum element: " << getMaxValue() << endl;
    }
};

int main() {
    cout << "Testing DynamicArray" << endl;
    DynamicArray baseArr(5);
    baseArr.setValue(0, 10);
    baseArr.setValue(1, -20);
    baseArr.setValue(2, 30);
    baseArr.setValue(3, -40);
    baseArr.setValue(4, 50);
    baseArr.print();

    cout << "\nTesting EnhancedDynamicArray" << endl;
    EnhancedDynamicArray arr1(5);
    arr1.setValue(0, 10);
    arr1.setValue(1, 20);
    arr1.setValue(2, 30);
    arr1.setValue(3, 40);
    arr1.setValue(4, 50);
    arr1.printStatistics();

    cout << "\nTest with 7 elements" << endl;
    EnhancedDynamicArray arr2(7);
    arr2.setValue(0, -50);
    arr2.setValue(1, 30);
    arr2.setValue(2, 80);
    arr2.setValue(3, -10);
    arr2.setValue(4, 0);
    arr2.setValue(5, 100);
    arr2.setValue(6, -30);
    arr2.printStatistics();

    cout << "\nException testing" << endl;
    try {
        EnhancedDynamicArray testArr(3);
        testArr.setValue(5, 10);
    } catch (const out_of_range& e) {
        cout << "Caught out_of_range: " << e.what() << endl;
    }

    try {
        EnhancedDynamicArray testArr(3);
        testArr.setValue(0, 150);
    } catch (const invalid_argument& e) {
        cout << "Caught invalid_argument: " << e.what() << endl;
    }

    try {
        EnhancedDynamicArray testArr(3);
        testArr.addValue(200);
    } catch (const invalid_argument& e) {
        cout << "Caught invalid_argument: " << e.what() << endl;
    }

    try {
        EnhancedDynamicArray emptyArr(0);
        emptyArr.calculateAverage();
    } catch (const runtime_error& e) {
        cout << "Caught runtime_error: " << e.what() << endl;
    }

    return 0;
}