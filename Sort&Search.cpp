#include <iostream>
#include <vector>
using namespace std;


//---------------------------------------------------------------------------------------------------------------

// MERGESORT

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
        int auxx[l+f-1];
        while(i<=mid&&j<=l)
        {
            if(aux[i]>aux[j])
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
        while(i<=mid)
        {
            auxx[k] = aux[i];
            i++;
            k++;
        }
        while(j<=l)
        {
            auxx[k] = aux[j];
            j++;
            k++;
        }
        int z = 0;
        //copying elements from new array to old array
        for(int p = f; p<=l; p++)
        {
            aux[p] = auxx[z];
            z++;
        }
    }
}

//---------------------------------------------------------------------------------------------------------------


// SELECTION SORT

//---------------------------------------------------------------------------------------------------------------

// INSERTION SORT


//---------------------------------------------------------------------------------------------------------------

// QUICK SORT

int partition( int arr[], int s, int e) {

    int pivot = arr[s];

    int cnt = 0;
    for(int i = s+1; i<=e; i++) {
        if(arr[i] <=pivot) {
            cnt++;
        }
    }

    //place pivot at right position
    int pivotIndex = s + cnt;
    swap(arr[pivotIndex], arr[s]);

    //left and right wala part smbhal lete h 
    int i = s, j = e;

    while(i < pivotIndex && j > pivotIndex) {

        while(arr[i] <= pivot) 
        {
            i++;
        }

        while(arr[j] > pivot) {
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
    while(l<=r){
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