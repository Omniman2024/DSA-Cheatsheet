#include <iostream>
#include <algorithm> 
#include <queue>

using namespace std;

class MaxHeap{
    public:
        int arr[100];
        int size = 0;

        MaxHeap(){
            arr[0] = -1;
            size = 0;
        }

        void insert(int val){
            size++;
            int index = size;
            arr[index] = val;
            while(index > 1){
                int parent = index / 2;
                if(arr[parent] < arr[index]){
                    swap(arr[parent], arr[index]);
                    index = parent;
                }
                else{
                    return;
                }
            }
        }
        // deleting the root node (max value) from the heap
        void deletefromheap(){
            if(size == 0){
                cout << "Nothing to delete" << endl;
                return;
            }
            arr[1] = arr[size];
            size--;
            int i = 1;
            while(i <= size){
                int leftindex = 2 * i;
                int rightindex = 2 * i + 1;
                int largest = i;
                if(leftindex <= size && arr[leftindex] > arr[largest]){
                    largest = leftindex;
                }
                if(rightindex <= size && arr[rightindex] > arr[largest]){
                    largest = rightindex;
                }
                if(largest == i){
                    return;
                }
                swap(arr[i], arr[largest]);
                i = largest;
            }
        }
        void print(){
            for(int i = 1; i <= size; i++){
                cout << arr[i] << " ";
            }
            cout << endl;
        }
};
// the below function sends the integer at index i to it's correct place according to the max-heap property
void heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i;     
    int right = 2 * i + 1; 
    if (left <= n && arr[largest] < arr[left]) {
        largest = left;
    }
    if (right <= n && arr[largest] < arr[right]) {
        largest = right;
    }
    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}
// the below function converts a random unsorted array into a max heap
void buildHeap(int arr[], int n) {
    // the reason the loop starts from n/2 is because in a complete BT represented as a 1-indexed array, all elements from index |__n/2__| + 1 to 'n' are leaf nodes (nodes with no children).Because a leaf node has no children, it cannot violate the Max-Heap property with respect to its downward branches—it is already a valid heap by default!
    for (int i = n / 2; i > 0; i--) {
        heapify(arr, n, i);
    }
}
// the below function is a sorting algo which converts given arr to ascending order
void heapSort(int arr[], int n){
    buildHeap(arr, n); // this function is only necessary if given arr in input is not already a max-heap, so we convert it into one
    int size = n;
    while(size > 1){
        swap(arr[size],arr[1]); // since root node is max element (max-heap property) we shift it to the last
        size--; // decrease the size of the heap
        heapify(arr,size,1); // bring the new root node to it's correct position according to max-heap property
    }
}



int main(){
    priority_queue<int> maxHeap;
    maxHeap.push(3);
    maxHeap.push(4);
    maxHeap.push(10);
    maxHeap.pop();
    maxHeap.size();
    maxHeap.empty();
    priority_queue<int, vector<int>, greater<int>> minHeap;
    return 0;
}