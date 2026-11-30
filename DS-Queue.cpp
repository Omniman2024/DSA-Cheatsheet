#include <iostream>

using namespace std;

class Queue{
    int* arr;
    int qfront;
    int rear;
    int size;
    public:
        Queue(){
           size = 100001;
           arr = new int[size];
           qfront = 0;
           rear = 0;
        }
        bool isEmpty(){
            if(qfront==rear){
                return 1;
            }
            else{
                return 0;
            }
        }
        void enqueue(int data){
            if(rear==size)
                cout<<"Queue is Full\n"<< endl;
            else{
                arr[rear] = data;
                rear++;
            }
        }
        int dequeue(){
            if(qfront==rear)
                return -1;
            else{
                int ans = arr[qfront];
                arr[qfront] = -1;
                qfront++;
                return ans;

            }
            
        }
        int front(){
            if(qfront==rear){
                return -1;
            }
            else{
                return arr[qfront];
            }
        }
        ~Queue(){
            delete[] arr;
        }
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////

class CircularQueue{
    int* arr;
    int front;
    int rear;
    int size;
    public:
        CircularQueue(int n){
            size = n;
            arr = new int[size];
            front = rear = -1;
        }
        bool enqueue(int value){
            if((rear+1)%size==front){
                cout << "Queue is Full";
                return 0;
            }
            else if(front==-1){
                front = rear = 0;
            }
            else if(rear==size-1 && front!=0){
                rear = 0;
            }
            else{
                rear++;
            }
            arr[rear]=value;
            return 1;
        }
        int dequeue(){
            if(front==-1){
                cout << "Queue is Empty" << endl;
                return -1;
            }
            int ans = arr[front];
            arr[front] = -1;
            if(front == rear){ 
                front = rear = -1;
            }
            else if(front == size-1){
                front = 0;
            }
            else{
                front++;
            }
            return ans;
        }
        ~CircularQueue(){
            delete[] arr;
        }
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////

class Deque
{	
    int *arr;
    int front;
    int rear;
    int size;
    public:
        Deque(int n)
        {
            size = n;
            arr = new int[n];
            front = -1;
            rear = -1;
        }
        bool pushFront(int x)
        {
            if( isFull() ) {
                return false;
            }
            else if(isEmpty()) {
                front  = rear = 0;
            }
            else if(front == 0 && rear != size-1) {
                front = size-1;
            } 
            else
            {
                front--;
            }
            arr[front] = x;
            return true;
        }

        
        bool pushRear(int x)
        {
            if( isFull() ) {
                return false;
            }
            else if(isEmpty()) {
                front  = rear = 0;
            }
            else if(rear == size-1 && front != 0) {
                rear = 0;
            } 
            else
            {
                rear++;
            }
            arr[rear] = x;
            return true;
        }

        int popFront()
        {
            if(isEmpty()){
                return -1;
            }
            int ans = arr[front];
            arr[front] = -1;
            if(front == rear) { 
                front = rear = -1;
            }
            else if(front == size - 1) {
                front = 0; 
            }
            else
            {
                front++;
            }
            return ans;
        }

        
        int popRear()
        {
            if(isEmpty()){
                return -1;
            }
            int ans = arr[rear];
            arr[rear] = -1;
            if(front == rear) { 
                front = rear = -1;
            }
            else if(rear == 0) {
                rear = size-1; 
            }
            else
            {
                rear--;
            }
            return ans;
        }

        
        int getFront()
        {
            if(isEmpty()){
                return -1;
            }
            return arr[front];
        }

        
        int getRear()
        {
            if(isEmpty()){
                return -1;
            }
            return arr[rear];
        }

        
        bool isEmpty()
        {
            if(front == -1)
                return true;
            else
                return false;
        }

        
        bool isFull()
        {
            if( (front == 0 && rear == size-1) || (front != 0 && rear == front - 1) ) {
                return true;
            }
            else
            {
                return false;
            }
        }
        ~Deque() {
            delete[] arr;
        }
};



////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Stack using Queue(1)
#include <queue>

class MyStack {
private:
    queue<int> q;

public:
    MyStack() {}
    void push(int x) {
        int currentSize = q.size();
        q.push(x);
        for (int i = 0; i < currentSize; i++) {
            q.push(q.front());
            q.pop();
        }
    }
    int pop() {
        int topElement = q.front();
        q.pop();
        return topElement;
    }
    int top() {
        return q.front();
    }
    bool empty() {
        return q.empty();
    }
};