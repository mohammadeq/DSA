// Programming Assignment #2 Course "Algorithm specialization by stranford"

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;


long long merge(vector<int>& a, int first, int mid, int last){
    int i = first;
    int j =  mid + 1;
    
    vector<int> sorted;
    sorted.reserve(last-first + 1);
    long long counter = 0;
    while (i <= mid && j <= last) {
        if (a[i] <= a[j]) { 
            sorted.push_back(a[i++]);
        } else {
            sorted.push_back(a[j++]);
            counter += (mid - i + 1);
    }
    while (i <= mid) sorted.push_back(a[i++]);
    while (j <= last) sorted.push_back(a[j++]);

    
    for(int i =0; i < sorted.size(); i++)
        a[first + i] = sorted[i];
    return counter;

}


long long MergeSortCountInversion(vector<int>& a, int first, int last){
    if (first >= last)
        return 0;
    long long inversion = 0;
    int mid = first + (last -first) / 2; 
    inversion += MergeSortCountInversion(a, first, mid);
    inversion += MergeSortCountInversion(a, mid+1, last);
    inversion += merge(a, first, mid, last);
    return inversion;
}

int main(){
    ifstream file("integerArray.txt");
    if(!file.is_open()){
        cerr << "Error opening file. \n";
        return 1;
    }
    vector<int> numbers;
    int number;
    while(file >> number)
        numbers.push_back(number);
    long long inversion_number = MergeSortCountInversion(numbers, 0, numbers.size()-1);
    cout << inversion_number << " " << endl;
    return 0;
}
