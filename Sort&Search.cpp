#include <iostream>
#include <vector>
using namespace std;


//---------------------------------------------------------------------------------------------------------------

// MERGESORT : T.C = O(NlogN)

void mergeSort(int*aux, int f, int l)
{
    if(f==l)
    {
        return;
    }
    else
    {
        int mid = (f+l)/2;
        //recursive calls for mergesort
        mergeSort(aux,f,mid);
        mergeSort(aux,mid+1,l);
        //merging the sorted arrays
        int k = 0;
        int i = f;
        int j = mid+1;
        //creating new array
        vector<int> auxx(l - f + 1);
        while(i <= mid && j <= l)
        {
            if(aux[i] > aux[j])
            {
                auxx[k] = aux[j];
                j++;
            }
            else
            {
                auxx[k] = aux[i];
                i++;
            }
            k++;      
        }
        while(i <= mid)
        {
            auxx[k] = aux[i];
            i++;
            k++;
        }
        while(j <= l)
        {
            auxx[k] = aux[j];
            j++;
            k++;
        }
        int z = 0;
        //copying elements from new array to old array
        for(int p = f; p <= l; p++)
        {
            aux[p] = auxx[z];
            z++;
        }
    }
}

//---------------------------------------------------------------------------------------------------------------

// SELECTION SORT : T.C = O(N^2)
void selectionSort(vector<int>& nums) {
    int n = nums.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (nums[j] < nums[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swap(nums[i], nums[minIdx]);
        }
    }
}

//---------------------------------------------------------------------------------------------------------------

// INSERTION SORT : T.C  = O(N^2)
void insertionSort(vector<int>& nums) {
    int n = nums.size();
    for (int i = 1; i < n; i++) {
        int key = nums[i]; 
        int j = i - 1;
        while (j >= 0 && nums[j] > key) {
            nums[j + 1] = nums[j];
            j--;
        }
        nums[j + 1] = key;
    }
}

//---------------------------------------------------------------------------------------------------------------

// BUBBLE SORT : T.C = O(N^2)
void bubbleSort(vector<int>& nums) {
    int n = nums.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (nums[j] > nums[j + 1]) {
                swap(nums[j], nums[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

//---------------------------------------------------------------------------------------------------------------

// QUICK SORT : T.C = O(NlogN)

int partition( int arr[], int s, int e) {
    int pivot = arr[s];
    int cnt = 0;
    for(int i = s+1; i<=e; i++) {
        if(arr[i] <= pivot) {
            cnt++;
        }
    }
    //place pivot at right position
    int pivotIndex = s + cnt;
    swap(arr[pivotIndex], arr[s]);
    //left and right wala part smbhal lete h 
    int i = s, j = e;
    while(i < pivotIndex && j > pivotIndex) {
        while(i < pivotIndex && arr[i] <= pivot) 
        {
            i++;
        }
        while(j > pivotIndex && arr[j] > pivot) {
            j--;
        }
        if(i < pivotIndex && j > pivotIndex) {
            swap(arr[i++], arr[j--]);
        }
    }
    return pivotIndex;
}

void quickSort(int arr[], int s, int e) {
    //base case
    if(s >= e) 
        return ;
    //partition
    int p = partition(arr, s, e);
    //left part sort karo
    quickSort(arr, s, p-1);
    //right wala part sort karo
    quickSort(arr, p+1, e);
}

//---------------------------------------------------------------------------------------------------------------


// BINARY SEARCH

int binarySearch(vector<int>& nums, int target){
    int l = 0;
    int r = nums.size() - 1;
    while(l <= r){
        int mid = l + (r - l)/2;
        if (nums[mid]==target){
            return mid;
        }
        else if(nums[mid]<target){
            l = mid + 1;
        }
        else{
            r = mid - 1;
        }
    }
    //-1 will be returned if target is not found in given array
    //if target is found in given array then it's index would be returned
    return -1;
}


//---------------------------------------------------------------------------------------------------------------

// SWAP 

void swap(int& a, int& b)
{
    int temp;
    temp = a;
    a = b;
    b = temp;
}

//---------------------------------------------------------------------------------------------------------------


int main()
{
    
}