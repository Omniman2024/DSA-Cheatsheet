#include <iostream>
#include <vector>

using namespace std;

class Node{
    public:
        int data;
        Node* left;
        Node* right;

        Node(int d){
            this->data = d;
            this->left = NULL;
            this->right = NULL;
        }
};

Node* InsertIntoBST(Node* &root, int d){
    if(root == NULL){
        root = new Node(d);
        return root;
    }
    if(d > root->data){
        root->right = InsertIntoBST(root->right, d);
    }
    else{
        root->left = InsertIntoBST(root->left, d);
    }
    return root;
}

bool SearchInBST(Node* root, int x){
    if(root == NULL){
        return false;
    }
    else if(root->data == x){
        return true;
    }
    else if(root->data > x){
        return SearchInBST(root->left,x);
    }
    else{
        return SearchInBST(root->right,x);
    }
}

int MinValueInBST(Node* root){
    Node* temp = root;
    while(temp->left!=NULL){
        temp = temp->left;
    }
    return temp->data;
}

int MaxValueInBST(Node* root){
    Node* temp = root;
    while(temp->right!=NULL){
        temp = temp->right;
    }
    return temp->data;
}

void TakeInput(Node* &root){
    int data;
    cin >> data;
    while(data!=-1){
        root = InsertIntoBST(root,data);
        cin >> data;
    }
}

Node* DeleteFromBST(Node* root, int val){
    if(root == NULL){
        return root;
    }
    if(root->data == val){
        if(root->left ==NULL && root->right ==NULL){
            delete root;
            return NULL;
        }
        else if(root->left != NULL && root->right == NULL){
            Node* temp = root->left;
            delete root;
            return temp;
        }
        else if(root->right != NULL && root->left == NULL){
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if(root->left != NULL && root->right != NULL){
            int mini = MinValueInBST(root->right);
            root->data = mini;
            root->right = DeleteFromBST(root->right, mini);
            return root;
        }
    }
    else if(root->data > val){
        root->left = DeleteFromBST(root->left, val);
        return root;
    }
    else {
        root->right = DeleteFromBST(root->right, val);
        return root;
    }
}  
//--------------------------------------------------------------------------------------------------------------------------------------
// PROBLEM : Merge 2 BST's where m and n are number of nodes in BST 1 and 2
// T.C = O(m+n)
// S.C = O(m+n)
void Inorder(Node* root, vector<int> &inorder){
    if(root==NULL){
        return;
    }
    Inorder(root->left, inorder);
    inorder.push_back(root->data);
    Inorder(root->right, inorder);
}

vector<int> MergeArray(vector<int>a, vector<int>b){
    vector<int>ans(a.size()+b.size());
    int i = 0;
    int j = 0;
    int k = 0;
    while(i < a.size() && j < b.size()){
        if(a[i]<b[j]){
            ans[k++] = a[i];
            i++;
        }
        else{
            ans[k++] = b[j];
            j++;
        }
    }
    while(i < a.size()){
        ans[k++] = a[i];
        i++;
    }
    while(j < b.size()){
        ans[k++] = b[j];
        j++;
    }
    return ans;
}

Node* InorderToBST(int s, int e, vector<int> &in){
    if(s>e){
        return NULL;
    }
    int mid = (s+e)/2;
    Node* root = new Node(in[mid]);
    root->left = InorderToBST(s,mid-1,in);
    root->right = InorderToBST(mid+1,e,in);
    return root;
}

Node* MergeBST(Node* root1, Node* root2){
    vector<int> bst1,bst2; // Time: O(1), Space: O(N) and O(M)
    Inorder(root1, bst1); // Time: O(N), Space: O(N)
    Inorder(root2, bst2); // Time: O(M), Space: O(M)
    vector<int> mergedArray = MergeArray(bst1,bst2); // Time: O(N+M), Space: O(N+M)
    int start = 0, end = mergedArray.size()-1; // Time: O(1)
    return InorderToBST(start, end, mergedArray); // Time: O(N+M), Space: O(log(N))
}
//--------------------------------------------------------------------------------------------------------------------------------------
// PROBLEM : Merge 2 BST's (optimized) where m and n are number of nodes in BST 1 and 2; and h1 and h2 are heights of BST 1 and 2
// T.C = O(m+n)
// S.C = O(h1+h2)
void ConvertIntoSortedDoubleLL(Node* root, Node* &head){
    if(root==NULL){
        return;
    }
    ConvertIntoSortedDoubleLL(root->right, head);
    root->right = head;
    if(head!=NULL){
        head->left = root;
    }
    head = root;
    ConvertIntoSortedDoubleLL(root->left, head);
}

Node* MergeLL(Node* head1, Node* head2){
    Node* head = NULL;
    Node* tail = NULL;
    while(head1!=NULL && head2!=NULL){
        if(head1->data < head2->data){
            if(head==NULL){
                head = head1;
                tail = head1;
                head1 = head1->right;
            }
            else{
                tail->right = head1;
                head1->left = tail;
                tail = head1;
                head1 = head1->right;
            }
        }
        else{
            if(head==NULL){
                head = head2;
                tail = head2;
                head2 = head2->right;
            }
            else{
                tail->right = head2;
                head2->left = tail;
                tail = head2;
                head2 = head2->right;
            }

        }
    }
    while(head1!=NULL){
        tail->right = head1;
        head1->left = tail;
        tail = head1;
        head1 = head1->right;
    }
    while(head2!=NULL){
        tail->right = head2;
        head2->left = tail;
        tail = head2;
        head2 = head2->right;
    }
    return head;
}

Node* SortedLLtoBST(Node* &head, int n){
    if(n<=0 || head==NULL){
        return NULL;
    }
    Node* left = SortedLLtoBST(head,n/2);
    Node* root = head;
    root->left = left;
    head = head->right;
    root->right = SortedLLtoBST(head,n-n/2-1);
    return root;

}

int CountNodes(Node* head){
    int count = 0;
    Node* temp = head;
    while(temp!=NULL){
        count++;
        temp = temp->right;
    }
    return count;
}

Node* MergeBSTusingLL(Node* root1, Node* root2){
    Node* head1 = NULL;
    ConvertIntoSortedDoubleLL(root1,head1);
    head1->left = NULL;
    Node* head2 = NULL;
    ConvertIntoSortedDoubleLL(root2,head2);
    head2->left = NULL;
    Node* head = MergeLL(head1,head2);
    return SortedLLtoBST(head,CountNodes(head));
}
//--------------------------------------------------------------------------------------------------------------------------------------
class info{
    public:
        int maxi;
        int mini;
        bool isBST;
        int size;
};

info solve(Node* root, int &ans){
    if(root == NULL){
        return {INT_MIN,INT_MAX,true,0};
    }
    info left = solve(root->left, ans);
    info right = solve(root->right, ans);

    info currNode;
    currNode.size = left.size + right.size + 1;
    currNode.maxi = max(root->data, right.maxi);
    currNode.mini = min(root->data, left.mini);

    if(left.isBST && right.isBST && (root->data > left.maxi && root->data < right.mini)){
        currNode.isBST = true;
    }
    else{
        currNode.isBST = false;
    }

    if(currNode.isBST){
        ans = max(ans,currNode.size);
    }
    return currNode;
}

int LargestBSTinBT(Node* root){
    int maxSize = 0;
    info temp = solve(root, maxSize);
    return maxSize;
}