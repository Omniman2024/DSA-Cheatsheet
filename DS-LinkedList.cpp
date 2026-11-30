#include <iostream>
#include <map>
#include <unordered_map>
using namespace std; 




//---------------------------------------------------------------------------------------------------------------

// Singly Linked List

class Node{
    public:
        int data;
        Node* next;
        Node* random;
        Node(int data){
            this->data=data;
            this->next=NULL;
        }
        ~Node() {
            Node* curr = this->next;
            this->next = NULL; 

            while (curr != NULL) {
                Node* nextNode = curr->next; 
                curr->next = NULL;           
                delete curr;                
                curr = nextNode;             
            }
        }
};

void Print(Node* head){
    Node* temp = head;
    while(temp != NULL){
        cout << temp->data << " ";
        temp = temp->next;
    }
}

int GetLength(Node* head){
    Node* temp = head;
    int num = 0;
    while(temp!=NULL){
        num++;
        temp = temp->next;
    }
    return num;
}

void InsertAtHead(Node* &head, int d){
    Node* temp = new Node(d);
    temp->next = head;
    head = temp;
}

void InsertAtTail(Node* &tail, int d){
    Node* temp = new Node(d);
    tail->next = temp;
    tail = tail->next;
}

void InsertAtPosition(Node* &head, Node* &tail, int d, int pos){
    if(pos < 1){
        return;
    }
    Node* check = head;
    int lengthofLL = 1;
    while(check->next != NULL){
        check = check->next;
        lengthofLL++;
    }
    if(pos > lengthofLL+1){
        return;
    }
    if(pos == 1){
        InsertAtHead(head,d);
        return;
    }
    Node* temp = head;
    int count = 1;
    while(count < pos-1){
        temp = temp->next;
        count++;
    }
    if(temp->next == NULL){
        InsertAtTail(tail,d);
        return;
    }
    Node* NodeToInsert = new Node(d);
    NodeToInsert->next = temp->next;
    temp->next = NodeToInsert;
}

void DeleteNode(int position, Node* &head, Node* &tail){
    Node* check = head;
    if((position > GetLength(head)) || (position < 1)){
        return;
    }
    if(position == 1){
        Node* temp = head;
        head = head->next;
        temp->next = NULL;
        delete temp;
    }
    else{
        Node* curr = head;
        Node* prev = NULL;
        int cnt = 1;
        while(cnt < position){
            prev = curr;
            curr = curr->next;
            cnt++;
        }
        prev->next = curr->next;
        curr->next = NULL;
        if(position = GetLength(head)-1){
            tail = prev;
        }
        delete curr;
    }
}

void ReverseLinkedList(Node* &head){
    Node* curr = head;
    Node* prev = NULL;
    while(curr != NULL){
        Node* forward = curr -> next;
        curr -> next = prev;
        prev = curr;
        curr = forward;
    }
    head = prev;
}

Node* ReverseLLinKgroup(Node* head, int k){
    if(head == NULL){
        return NULL;
    }
    Node* forward = NULL;
    Node* curr = head;
    Node* prev = NULL;
    int count = 0;
    while(curr != NULL && count < k){
        forward = curr -> next;
        curr -> next = prev;
        prev = curr;
        curr = forward;
        count++;
    }

    if(forward != NULL){
        head -> next = ReverseLLinKgroup(forward,k);
    }
    return prev;
}


int MiddleOfLinkedList(Node* &head){
    Node* a = head;
    Node* b = head;
    if(GetLength(head)%2 != 0){
        while(b->next != NULL){
            a = a -> next;
            b = b -> next -> next;
        }
        return a -> data;
    }
    else{
        while(b->next->next != NULL){
            a = a -> next;
            b = b -> next -> next;
        }
        return a -> data;
    }
}

bool DetectLoop(Node* head){
    if(head==NULL){
        return false;
    }
    map<Node*,bool> visited;
    Node* temp = head;
    while(temp != NULL){
        if(visited[temp] == true){
            cout << temp -> data << endl;
            return true;
        }
        visited[temp] = true;
        temp = temp -> next;
    }
    return false;
}

Node* FloydDetectLoop(Node* head){
    if(head==NULL){
        return NULL;
    }
    Node* slow = head;
    Node* fast = head;
    while(slow != NULL && fast != NULL){
        fast = fast -> next;
        if(fast!=NULL){
            fast = fast -> next;
        }
        slow = slow -> next;
        if(slow == fast){
            cout << slow -> data << endl;
            return slow;
        }
    }
    return NULL;
}

Node* GetStartingLoopingNode(Node* head){
    if(head==NULL){
        return NULL;
    }
    Node* intersection = FloydDetectLoop(head);
    Node* slow = head;
    if(intersection ==NULL){
        return NULL;
    }
    while(slow != intersection){
        slow = slow -> next;
        intersection = intersection -> next;
    }
    return slow;
}

Node* RemoveLoop(Node* head){
    if(head == NULL){
        return NULL;
    }
    Node* start = GetStartingLoopingNode(head);
    Node* temp = start;
    if(start == NULL){
        return head;
    }
    while(temp->next != start){
        temp = temp->next;
    }
    temp->next = NULL;
    return head;
}

Node* RemoveDuplicatesSorted(Node* head){
    if(head==NULL){
        return NULL;
    }
    Node* curr = head;
    while(curr!=NULL){
        if(curr->next!=NULL && (curr->data == curr->next->data)){
            Node* next_next = curr->next->next;
            Node* nodetodelete = curr->next;
            delete(nodetodelete);
            curr->next=next_next;
        }
        else{
            curr = curr->next;
        }
    }
    return head;
}

Node* RemoveDuplicatesUnsorted(Node* head){
    if(head==NULL || head->next==NULL){
        return head;
    }
    Node* curr = head;
    Node* prev = NULL;
    map<int,bool> exist;
    while(curr!=NULL){
        int temp = curr->data;
        if(exist[temp]==true){
            Node* nodeToDelete = curr;
            prev->next = curr->next;
            curr=curr->next;
            nodeToDelete->next=NULL;
            delete nodeToDelete;
        }
        else{
            exist[temp] = true;
            prev = curr;
            curr = curr->next;
        }
    }
    return head;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

Node* solve(Node* first, Node* second) {
    if(first->next == NULL){
        first->next = second;
        return first;
    }
    Node* curr1 = first;
    Node* next1 = curr1 -> next;
    Node* curr2 = second;
    while(next1 != NULL && curr2 != NULL) {
        if((curr2 -> data >= curr1 -> data) && (curr2 -> data <= next1 -> data)) {
            Node* next2 = curr2->next;
            curr1 -> next = curr2;
            curr2 -> next = next1;
            curr1 = curr2;
            curr2 = next2;
        }
        else {
            curr1 = next1;
            next1 = next1->next; 
        }   
    }
    if(curr2 != NULL){
        curr1->next = curr2;
    }
    return first; 
}
Node* sortTwoLists(Node* first, Node* second)
{
    if(first == NULL)
        return second;
    if(second == NULL)
        return first;
    if(first -> data <= second -> data ){
        return solve(first, second);
    }
    else
    {
        return solve(second, first);
    }
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

Node* getMid(Node* head){
    Node* slow = head;
    Node* fast = head->next;
    while(fast!=NULL && fast->next!=NULL){
        fast = fast->next->next;
        slow = slow->next;
    }
    return slow;
}
bool IsPalindrome(Node* head){
    if(head == NULL || head->next == NULL){
        return true;
    }
    Node* middle = getMid(head);
    Node* temp = middle->next;
    middle->next = NULL;
    ReverseLinkedList(temp);
    Node* head1 = head;
    Node* head2 = temp;
    bool isPalindrome = true;
    while(head1 != NULL && head2 != NULL){
        if(head1->data != head2->data){
            isPalindrome = false;
            break;
        }
        head1 = head1->next;
        head2 = head2->next;
    }
    return isPalindrome;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// T.C = O(N), S.C = O(N)
Node* cloneLinkedListbyMap(Node* head){
    // cloning the next ptrs
    Node* cloneHead = NULL;
    Node* cloneTail = NULL;
    Node* temp = head;
    while(temp!=NULL){
        InsertAtTail(cloneHead, temp->data);
        temp = temp->next;
    }
    // mapping cloned node and OG node
    unordered_map<Node*, Node*> OldtoNew;
    Node* originalNode = head;
    Node* cloneNode = cloneHead;
    while(originalNode!=NULL&&cloneNode!=NULL){
        OldtoNew[originalNode] = cloneNode;
        originalNode = originalNode->next;
        cloneNode = cloneNode->next;
    }
    originalNode = head;
    cloneNode = cloneHead;
    // mapping the random ptr's
    while(originalNode!=NULL){
        cloneNode->random = OldtoNew[originalNode->random];
        originalNode = originalNode->next;
        cloneNode = cloneNode->next;
    }
    return cloneHead;
}


// T.C = O(N), S.C = O(1)
void InsertTail(Node* &head, Node* &tail, int d){
    Node* newNode = new Node(d);
    if(head == NULL){
        head = newNode;
        tail = newNode;
    }
    else{
        tail -> next = newNode;
        tail = newNode;
    }
}

Node* copyList(Node* head){
    Node* cloneHead = NULL;
    Node* cloneTail = NULL;
    Node* temp = head;
    while(temp!=NULL){
        InsertTail(cloneHead, cloneTail, temp->data);
        temp = temp -> next;
    }
    Node* originalNode = head;
    Node* cloneNode = cloneHead;
    while(originalNode != NULL && cloneNode != NULL){
        Node* next = originalNode -> next;
        originalNode -> next = cloneNode;
        originalNode = next;
        next = cloneNode -> next;
        cloneNode -> next = originalNode;
        cloneNode = next;
    }
    Node* temp = head;
    while(temp != NULL){
        if(temp->next!=NULL){
            if(temp->random!=NULL){
                temp -> next -> random = temp -> random -> next;
            }
            else{
                temp->next = temp->random;
            }
        }
        temp = temp->next->next;
    }
    originalNode = head;
    cloneNode = cloneHead;
    while(originalNode!=NULL && cloneNode!=NULL){
        originalNode->next = cloneNode->next;
        originalNode = originalNode->next;
        if(originalNode!=NULL){
            cloneNode->next= originalNode->next;
        }
        cloneNode = cloneNode->next;
    }
    return cloneHead;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

Node* findMid(Node* head) {
    Node* slow = head;
    Node* fast = head -> next;
    while(fast != NULL && fast -> next != NULL) {
        slow = slow -> next;
        fast = fast -> next -> next; 
    }
    return slow;
}
Node* merge(Node* left, Node* right) { 
    if(left == NULL)
        return right;
    if(right == NULL)
        return left;
    Node* ans = new Node(-1);
    Node* temp = ans;
    while(left != NULL && right != NULL) {
        if(left -> data < right -> data ) {
            temp -> next = left;
            temp = temp -> next; 
            left = left -> next;
        }
        else
        {
            temp -> next = right;
            temp = temp -> next; 
            right = right -> next;
        }
    }
    if(left != NULL) {
        temp -> next = left;
    }
    if(right != NULL) {
        temp -> next = right;
    }
    ans = ans -> next;
    return ans;
}
Node* mergeSort(Node* head) {
    if(head == NULL || head -> next == NULL) {
        return head;
    }
    Node* mid = findMid(head);
    Node* left = head;
    Node* right = mid -> next;
    mid -> next = NULL;
    left = mergeSort(left);
    right = mergeSort(right);
    Node* result = merge(left, right);
    return result;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// int main()
// {
//     Node* h = new Node(50);
//     Node* t = h;
//     InsertAtTail(t,60);
//     InsertAtTail(t,70);
//     InsertAtHead(h,40);
//     InsertAtHead(h,30);
//     Print(h);
//     cout << endl;
//     Node* a = cloneLinkedListbyMap(h);
//     Print(a);
//     return 0;
// }


//---------------------------------------------------------------------------------------------------------------



// Doubly Linked List

class DNode{
    public:
        int data;
        DNode* next;
        DNode* prev;

        DNode(int data){
            this -> data=data;
            this -> next=NULL;
            this -> prev=NULL;
        }
        ~DNode() {
        DNode* curr = this->next;
        this -> next = NULL;
        this -> prev = NULL;
        while (curr != NULL) {
            DNode* nextNode = curr->next; 
            curr -> next = NULL;           
            curr -> prev = NULL;      
            delete curr;                 
            curr = nextNode;         
        }
    }
};

void Print(DNode* head){
    DNode* temp = head;
    while(temp != NULL){
        cout << temp -> data << " ";
        temp = temp -> next;
    }
}

int GetLength(DNode* head){
    DNode* temp = head;
    int num = 0;
    while(temp != NULL){
        num++;
        temp = temp -> next;
    }
    return num;
}

void InsertAtHead(DNode* &tail, DNode* &head, int d){
    if(head == NULL){
        DNode* temp = new DNode(d);
        head = temp;
        tail = temp;
    }
    else{    
        DNode* temp = new DNode(d);
        temp -> next = head;
        head -> prev = temp;
        head = temp;
    }
}

void InsertAtTail(DNode* &head, DNode* &tail, int d){
    if(tail == NULL){
        DNode* temp = new DNode(d);
        head = temp;
        tail = temp;
    }
    else{    
        DNode* temp = new DNode(d);
        tail -> next = temp;
        temp -> prev = tail;
        tail = tail -> next;
    }
}

void InsertAtPosition(DNode* &head, DNode* &tail, int d, int pos){
    if(pos < 1){
        return;
    }
    DNode* check = head;
    int lengthofLL = 1;
    while(check -> next != NULL){
        check = check -> next;
        lengthofLL++;
    }
    if(pos > lengthofLL + 1){
        return;
    }
    if(pos == 1){
        InsertAtHead(tail, head, d);
        return;
    }
    DNode* temp = head;
    int count = 1;
    while(count < pos - 1){
        temp = temp -> next;
        count++;
    }
    if(temp -> next == NULL){
        InsertAtTail(head, tail, d);
        return;
    }
    DNode* NodeToInsert = new DNode(d);
    NodeToInsert -> next = temp -> next;
    temp -> next -> prev = NodeToInsert;
    temp -> next = NodeToInsert;
    NodeToInsert -> prev = temp;
}

void DeleteNode(int position, DNode* & head, DNode* &tail) { 
    if(position == 1) {
        DNode* temp = head;
        temp -> next -> prev = NULL;
        head = temp ->next;
        temp -> next = NULL;
        delete temp;
    }
    else
    {
        DNode* curr = head;
        DNode* prev = NULL;
        int cnt = 1;
        while(cnt < position) {
            prev = curr;
            curr = curr -> next;
            cnt++;
        }
        curr -> prev = NULL;
        prev -> next = curr -> next;
        if(position = GetLength(head) - 1){
            tail = prev;
        }
        curr -> next = NULL;
        delete curr;
    }
}

// int main(){
//     Node* h = new Node(10);
//     Node* t = h;
//     Print(h);
//     cout << endl;
//     cout << "head" << h->data << endl;
//     cout << "tail" << t->data << endl;
//     InsertAtHead(t, h, 5);
//     Print(h);
//     cout << endl;
//     cout << "head" << h->data << endl;
//     cout << "tail" << t->data << endl;
//     InsertAtTail(h, t, 15);
//     Print(h);
//     cout << endl;
//     cout << "head" << h->data << endl;
//     cout << "tail" << t->data << endl;
//     InsertAtHead(t, h, 0);
//     Print(h);
//     cout << endl;
//     cout << "head" << h->data << endl;
//     cout << "tail" << t->data << endl;
//     InsertAtTail(h, t, 20);
//     Print(h);
//     cout << endl;
//     cout << "head" << h->data << endl;
//     cout << "tail" << t->data << endl;
//     InsertAtPosition(h, t, 12, 6);
//     Print(h);
//     cout << endl;
//     cout << "head" << h->data << endl;
//     cout << "tail" << t->data << endl;
//     DeleteNode(6, h, t);
//     Print(h);
//     cout << endl;
//     cout << "head" << h->data << endl;
//     cout << "tail" << t->data << endl;
// }


//---------------------------------------------------------------------------------------------------------------

// Circular Linked List

class CNode {
public:
    int data;
    CNode* next;
    CNode(int data) {
        this -> data = data;
        this -> next = this; 
    }
    ~CNode() {
        if (this -> next == NULL || this -> next == this) {
            this->next = NULL;
            return;
        }
        CNode* curr = this->next;
        this->next = NULL;
        while (curr != NULL) {
            CNode* nextNode = curr->next; 
            curr->next = NULL;           
            delete curr;             
            curr = nextNode;           
        }
    }
};
// inserting a , node with data = d, at ,node containing data = element.
void InsertNode(CNode* tail, int element, int d){
    if(tail == NULL){
        CNode* newnode = new CNode(d);
        tail = newnode;
        newnode -> next = newnode;
    }
    else{
        CNode* curr = tail;
        while(curr -> data != element){
            curr = curr -> next;
        }
        CNode* temp = new CNode(d);
        temp -> next = curr -> next;
        curr -> next = temp;
    }
}

void Print(CNode* tail){
    CNode* temp = tail;
    if(tail==NULL){
        return;
    }
    do {
        cout << tail -> data << " ";
        tail = tail -> next;
    }
    while(tail != temp);
    cout << endl;
}

void DeleteNode(Node* &tail, int value){
    if(tail==NULL){
        return;
    }
    else{
        Node* prev = tail;
        Node* curr = prev->next;
        while(curr->data!=value){
            prev = curr;
            curr = curr->next;
        }
        prev->next = curr->next;
        if(curr==prev){
            tail=NULL;
        }
        else if(tail==curr){
            tail = prev;
        }
        curr->next=NULL;
        delete curr;
    }
}

// int main(){
//     Node* tail = new Node(10);
//     tail->next = tail; // IMPORTANT LINE AS ELSE IT ACTS AS SINGLE LINEAR LINKED LIST, ALSO THEN MULTIPLE PRINT FUNCTIONS CRASH.
//     InsertNode(tail, 10, 20);
//     Print(tail);
//     InsertNode(tail, 10, 15);
//     Print(tail);
//     InsertNode(tail,20,30);
//     Print(tail);
//     InsertNode(tail,30,35);
//     Print(tail);
//     InsertNode(tail,20,25);
//     Print(tail);
// }