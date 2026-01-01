# include <iostream>

using namespace std;
class StackUsingArray{
    public:
    int *arr;
    int top;
    int size;

    StackUsingArray(int size){
        this->size = size;
        arr = new int[size];
        top = -1;
    }
    void push(int element){
        if(size - top > 1){
            top++;
            arr[top] = element;        
        }
        else{
            cout << "Stack Overflow" << endl;
        }
    }
    void pop(){
        if(top>=0){
            top--;
        }
        else{
            cout << "Stack Underflow" << endl;
        }
    }
    int peek(){
        if(top>=0){
            return arr[top];
        }
        else{
            cout << "Stack is Empty" << endl;
            return -1;
        }
    }
    bool IsEmpty(){
        if(top==-1){
            return true;
        }
        else{
            return false;
        }
    }
    void print(StackUsingArray stack){
        while(!stack.IsEmpty()){
            int num = stack.peek();
            stack.pop();
            cout << num << " ";
        }
    }

    void PushElementAtLast(StackUsingArray& stack, int element) {
        if (stack.IsEmpty()) {
            stack.push(element);
            return; 
        }
        int num = stack.peek();
        stack.pop();
        PushElementAtLast(stack, element);
        stack.push(num);
    }

    void ReverseStack(StackUsingArray stack){
        if(stack.IsEmpty()){
            return;
        }
        int num = stack.peek();
        stack.pop();
        ReverseStack(stack);
        PushElementAtLast(stack,num);
    }

};

class NStack
{
    int *arr;
    int *top;
    int *next;
    
    int n, s;
     
    int freespot;
    
public:
    NStack(int N, int S)
    {
        n = N;
        s = S;
        arr = new int[s];
        top = new int[n];
        next = new int[s];
        for(int i=0; i<n; i++) {
            top[i] = -1;
        }
        for(int i=0; i<s; i++) {
            next[i] = i+1;
        }
        next[s-1] = -1;
        freespot = 0;
    bool push(int x, int m)
    {
        if(freespot == -1) {
            return false;
        }
        int index = freespot;
        arr[index] = x;
        freespot = next[index];
        next[index] = top[m-1];
        top[m-1] = index;
        
        return true;
    }
    int pop(int m)
    {
        if(top[m-1] == -1) {
            return -1;
        }
        
        int index= top[m-1];
        
        top[m-1] = next[index];
        
        next[index] = freespot;
        
        freespot = index;
        
        return arr[index];
    }
};

int main(){
    StackUsingArray s(7);
    s.push(10);
    s.push(15);
    s.push(20);
    s.push(25);
    s.push(30);
    s.push(35);
    s.ReverseStack(s);
    s.print(s);
    return 0;
}