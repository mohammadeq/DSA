// Programming Assignment #3 Course "Algorithm specialization by stranford"
#include <iostream>
#include <vector>
#include <fstream>
#include <utility> 
using namespace std;

int partitionUsingFirstElement(vector<int> &arr, int first, int last){
    int pivot = arr[first];
    int i = first;
    for(int j = first+1; j <= last; j++){
        if(arr[j] < pivot){
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i], arr[first]);
    return i;
}

int partitionUsingLastElement(vector<int> &arr, int first, int last){
   swap(arr[first], arr[last]);
   return partitionUsingFirstElement(arr, first, last);
}



long long quickSort(vector<int> &arr, int first, int last){
    long long comparisons = last - first;

    if(first >= last)
        return 0;
    long long p = partitionUsingFirstElement(arr, first, last);
    comparisons += quickSort(arr, first,p-1);
    comparisons += quickSort(arr, p + 1, last);
    return comparisons;
}

long long quickSortLastPartition(vector<int> &arr, int first, int last){
    long long comparisons = last - first;

    if(first >= last)
        return 0;
    long long p = partitionUsingLastElement(arr, first, last);
    comparisons += quickSortLastPartition(arr, first,p-1);
    comparisons += quickSortLastPartition(arr, p + 1, last);
    return comparisons;
}

int partitionUsingMedian(vector<int> &arr, int first, int last) {
    int mid = first + (last - first) / 2;
    int median = first;

    if ((arr[first] < arr[mid] && arr[mid] < arr[last]) ||
        (arr[last] < arr[mid] && arr[mid] < arr[first])) {
        median = mid;
    } else if ((arr[first] < arr[last] && arr[last] < arr[mid]) ||
               (arr[mid] < arr[last] && arr[last] < arr[first])) {
        median = last;
    }

    swap(arr[first], arr[median]);
    return partitionUsingFirstElement(arr, first, last);
}


long long quickSortMedianPartition(vector<int> &arr, int first, int last){
    long long comparisons = last - first;

    if(first >= last)
        return 0;
    long long p = partitionUsingMedian(arr, first, last);
    comparisons += quickSortMedianPartition(arr, first,p-1);
    comparisons += quickSortMedianPartition(arr, p + 1, last);
    return comparisons;
}



int main(){
    ifstream file("Numbers_QuickSort.txt");
    if(!file.is_open()){
        cerr << "Error opening file. \n";
        return 1;
    }
    vector<int> numbers1;
    int number1;
    while(file >> number1)
        numbers1.push_back(number1);
    int n1 = numbers1.size();
    long long comparisonsFirstPartition = quickSort(numbers1, 0, n1 -1);
    ifstream file2("Numbers_QuickSort.txt");
    if(!file.is_open()){
        cerr << "Error opening file. \n";
        return 1;
    }
    vector<int> numbers2;
    int number2;
    while(file2 >> number2)
        numbers2.push_back(number2);
    int n2 = numbers2.size();
    long long comparisonsLastPartition = quickSortLastPartition(numbers2, 0, n2 -1);

    ifstream file3("Numbers_QuickSort.txt");
    if(!file.is_open()){
        cerr << "Error opening file. \n";
        return 1;
    }
    vector<int> numbers3;
    int number3;
    while(file3 >> number3)
        numbers3.push_back(number3);
    int n3 = numbers3.size();
    long long comparisonsMedianPartition = quickSortMedianPartition(numbers3, 0, n3 -1);

    cout << "Using first element for partition: "<< comparisonsFirstPartition << endl;
    cout << "Using last Element for partition: " << comparisonsLastPartition << endl;
    cout << "Using median Element for partition: " << comparisonsMedianPartition << endl;
    return 0;
}