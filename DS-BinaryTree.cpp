#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>

using namespace std;

class node{
    public:
        int data;
        node* left;
        node* right;
    node(int d){
        this->data = d;
        this->left = NULL;
        this->right = NULL;
    }
};

node* BuildTree(node* root){
    cout << "Enter the data:" << endl;
    int data;
    cin >> data;
    if(data == -1){
        return NULL;
    }
    root = new node(data);
    cout << "Enter data for inserting in left of " << data << endl;
    root->left = BuildTree(root->left);
    cout << "Enter data for inserting in right of " << data << endl;
    root->right = BuildTree(root->right);
    return root;
}

void LevelOrderTraversal(node* root){
    queue<node*> q;
    q.push(root);
    q.push(NULL);
    while(!q.empty()){
        node* temp = q.front();
        q.pop();
        if(temp == NULL){
            cout << endl;
            if(!q.empty()){
                q.push(NULL);
            }
        }
        else{
            cout << temp -> data << " ";
            if(temp -> left){
                q.push(temp -> left);
            }
            if(temp -> right){
                q.push(temp -> right);
            }
        }
    }
}

void InorderTraversal(node* root){
    if(root == NULL){
        return;
    }
    InorderTraversal(root->left);
    cout << root->data << " ";
    InorderTraversal(root->right);
}

void PreorderTraversal(node* root){
    if(root == NULL){
        return;
    }
    cout << root->data << " ";
    PreorderTraversal(root->left);
    PreorderTraversal(root->right);
}

void PostorderTraversal(node* root){
    if(root == NULL){
        return;
    }
    PostorderTraversal(root->left);
    PostorderTraversal(root->right);
    cout << root->data << " ";
}

void BuildFromLevelOrder(node* &root){
    queue<node*> q;
    cout << "Enter data for root" << endl;
    int data;
    cin >> data;
    root = new node(data);
    q.push(root);
    while(!q.empty()){
        node* temp = q.front();
        q.pop();
        cout << "Enter left node for: " << temp->data << endl;
        int leftdata;
        cin >> leftdata;
        if(leftdata!=-1){
            temp->left = new node(leftdata);
            q.push(temp->left);
        }
        cout << "Enter right node for: " << temp->data << endl;
        int rightdata;
        cin >> rightdata;
        if(rightdata!=-1){
            temp->right = new node(rightdata);
            q.push(temp->right);
        }
    }
}

//-------------------------------------------------------------------------------------------------------------------------------
int FindInorderIndex(vector<int>& inorder, int start, int end, int value){
    for(int i = start; i <= end; i++){
        if(inorder[i]==value) return i;
    }
    return -1;
}
node* SolveInorderPreorder(vector<int>& inorder, vector<int>& preorder, int& PreIdx, int InStart, int InEnd){
    if(InStart > InEnd) return NULL;
    int element = preorder[PreIdx];
    PreIdx++;
    node* root = new node(element);
    int position = FindInorderIndex(inorder, InStart, InEnd, element);
    root->left = SolveInorderPreorder(inorder, preorder, PreIdx, InStart, position-1);
    root->right = SolveInorderPreorder(inorder, preorder, PreIdx, position+1, InEnd);
    return root;
}
node* BuildPreorderInorder(vector<int>& preorder, vector<int>& inorder){
    int PreIdx = 0;
    return SolveInorderPreorder(inorder, preorder, PreIdx, 0, inorder.size()-1);
}
node* SolveInorderPostorder(vector<int>& inorder, vector<int>& postorder, int& PostIdx, int InStart, int InEnd){
    if(InStart > InEnd) return NULL;
    int element = postorder[PostIdx];
    PostIdx--;
    node* root = new node(element);
    int position = FindInorderIndex(inorder, InStart, InEnd, element);
    root->right = SolveInorderPostorder(inorder, postorder, PostIdx, position + 1, InEnd);
    root->left = SolveInorderPostorder(inorder, postorder, PostIdx, InStart, position - 1);
    return root;
}
node* BuildPostorderInorder(vector<int>& postorder, vector<int>& inorder){
    int PostIdx = postorder.size() - 1;
    return SolveInorderPostorder(inorder, postorder, PostIdx, 0, inorder.size()-1);
}
//-------------------------------------------------------------------------------------------------------------------------------

vector<int> MorrisInorder(node* root){
    vector<int> res;                                                 // printing always happens at curr node
    node* curr = root;
    while(curr!=NULL){
        if(curr->left==NULL){
            res.push_back(curr->data);                               // printing statement 1
            curr=curr->right;
        }
        else{
            node* pred = curr->left;
            while(pred->right!=NULL && pred->right!=curr){                                                // finding
                pred=pred->right;                                                                         // predecessor
            }
            if(pred->right==NULL){
                pred->right = curr;                                                                       // temporary link
                curr=curr->left;                                                                          //    creation
            }
            else{
                pred->right = NULL;
                res.push_back(curr->data);                           // printing statement 2              // temporary link                       
                curr = curr->right;                                                                       //    removal                                  
            }
        }
    }
    return res;
}

vector<int> MorrisPreorder(node* root){             // same as inorder code except 2nd printing statement is at different block of code
    vector<int> res;
    node* curr = root;
    while(curr!=NULL){
        if(curr->left==NULL){
            res.push_back(curr->data);                                           // printing statement 1
            curr=curr->right;
        }
        else{
            node* prev = curr->left;
            while(prev->right!=NULL && prev->right!=curr){
                prev=prev->right;
            }
            if(prev->right==NULL){
                res.push_back(curr->data);                                       // printing statement 2
                prev->right = curr;
                curr=curr->left;
            }
            else{
                prev->right = NULL;
                curr = curr->right;
            }
        }
    }
    return res;
}

vector<int> MorrisPostorder(node* root){        // same as preorder code except left <-> right and reverse at last
    vector<int> res;
    node* curr = root;
    while(curr!=NULL){
        if(curr->right==NULL){
            res.push_back(curr->data);                                           // printing statement 1
            curr=curr->left;
        }
        else{
            node* prev = curr->right;
            while(prev->left!=NULL && prev->left!=curr){
                prev=prev->left;
            }
            if(prev->left==NULL){
                res.push_back(curr->data);                                       // printing statement 1
                prev->left = curr;
                curr=curr->right;
            }
            else{
                prev->left = NULL;
                curr = curr->left;
            }
        }
    }
    reverse(res.begin(),res.end());
    return res;
}



int main(){
    node* root =NULL;
    root = BuildTree(root);
    vector<int>ans;
    ans = MorrisPostorder(root); 
    for(int i = 0; i < ans.size(); i++){
        cout << ans[i] << " ";
    }
    cout << endl;
    return 0;
}