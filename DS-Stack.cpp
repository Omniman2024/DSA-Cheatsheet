# include <iostream>
# include <stack>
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


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Infix, Postfix, Prefix
// Infix to Postfix
int prec(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return -1;
}
string infixToPostfix(string s) {
    stack<char> st;
    string result;
    for (char c : s) {
        if (isalnum(c)) {
            result += c;
        } else if (c == '(') {
            st.push(c);
        } else if (c == ')') {
            while (!st.empty() && st.top() != '(') {
                result += st.top();
                st.pop();
            }
            if (!st.empty()) st.pop();
        } else { 
            while (!st.empty() && (prec(st.top()) > prec(c) || 
                  (prec(st.top()) == prec(c) && c != '^'))) {
                result += st.top();
                st.pop();
            }
            st.push(c);
        }
    }
    while (!st.empty()) {
        result += st.top();
        st.pop();
    }
    return result;
}
// Postfix Evaluation
int evaluatePostfix(string s) {
    stack<int> st;
    for (char c : s) {
        if (isdigit(c)) {
            st.push(c - '0');
        } else {
            int val2 = st.top(); st.pop();
            int val1 = st.top(); st.pop();
            switch (c) {
                case '+': st.push(val1 + val2); break;
                case '-': st.push(val1 - val2); break;
                case '*': st.push(val1 * val2); break;
                case '/': st.push(val1 / val2); break;
            }
        }
    }
    return st.top();
}
// Infix to Prefix
string infixToPrefix(string s) {
    reverse(s.begin(), s.end());
    for (int i = 0; i < s.length(); i++) {
        if (s[i] == '(') s[i] = ')';
        else if (s[i] == ')') s[i] = '(';
    }
    stack<char> st;
    string result;
    for (char c : s) {
        if (isalnum(c)) {
            result += c;
        } else if (c == '(') {
            st.push(c);
        } else if (c == ')') {
            while (!st.empty() && st.top() != '(') {
                result += st.top();
                st.pop();
            }
            if (!st.empty()) st.pop();
        } else {
            while (!st.empty() && (prec(st.top()) > prec(c) || 
                  (prec(st.top()) == prec(c) && c == '^'))) {
                result += st.top();
                st.pop();
            }
            st.push(c);
        }
    }
}
// Prefix Evaluation
int evaluatePrefix(string s) {
    stack<int> st;
    for (int i = s.length() - 1; i >= 0; i--) {
        if (isdigit(s[i])) {
            st.push(s[i] - '0');
        } else {
            int val1 = st.top(); st.pop();
            int val2 = st.top(); st.pop();
            switch (s[i]) {
                case '+': st.push(val1 + val2); break;
                case '-': st.push(val1 - val2); break;
                case '*': st.push(val1 * val2); break;
                case '/': st.push(val1 / val2); break;
            }
        }
    }
    return st.top();
}




////////////////////////////////////////////////////////////////////////////////////////////////////////////////
class NStack
{
    int *arr;
    int *top;
    int *next; // dual purpose array : for occupied places, it represents stack links(index of element in arr just below the inserted element); for unoccupied places, it represents free links
    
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
    }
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
    int pop(int m) // pop is basically push written in reverse, note the steps a = b in push become b = a in pop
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






///////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Queue using Stack(2)
#include <stack>

class MyQueue {
public:
    stack<int> input;
    stack<int> output;

    MyQueue() {}
    void push(int x) {
        input.push(x);
    }
    int pop() {
        int val = peek(); 
        output.pop();
        return val;
    }
    int peek() {
        if (output.empty()) {
            while (!input.empty()) {
                output.push(input.top());
                input.pop();
            }
        }
        return output.top();
    }
    bool empty() {
        return input.empty() && output.empty();
    }
};