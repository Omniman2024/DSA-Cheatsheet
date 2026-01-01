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
    root = new node(data);
    if(data == -1){
        return NULL;
    }
    cout << "Enter data for inserting in left of" << data << endl;
    root->left = BuildTree(root->left);
    cout << "Enter data for inserting in right of" << data << endl;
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
        if(temp==NULL){
            cout << endl;
            if(!q.empty()){
                q.push(NULL);
            }
        }
        else{
            cout << temp->data << " ";
            if(temp->left){
                q.push(temp->left);
            }
            if(temp->right){
                q.push(temp->right);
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

vector<int> MorrisInorder(node* root){
    vector<int> res;
    node* curr = root;
    while(curr!=NULL){
        if(curr->left==NULL){
            res.push_back(curr->data);
            curr=curr->right;
        }
        else{
            node* prev = curr->left;
            while(prev->right!=NULL && prev->right!=curr){
                prev=prev->right;
            }
            if(prev->right==NULL){
                prev->right = curr;
                curr=curr->left;
            }
            else{
                prev->right = NULL;
                res.push_back(curr->data);
                curr = curr->right;
            }
        }
    }
    return res;
}

vector<int> MorrisPreorder(node* root){
    vector<int> res;
    node* curr = root;
    while(curr!=NULL){
        if(curr->left==NULL){
            res.push_back(curr->data);
            curr=curr->right;
        }
        else{
            node* prev = curr->left;
            while(prev->right!=NULL && prev->right!=curr){
                prev=prev->right;
            }
            if(prev->right==NULL){
                res.push_back(curr->data);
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

vector<int> MorrisPostorder(node* root){
    vector<int> res;
    node* curr = root;
    while(curr!=NULL){
        if(curr->right==NULL){
            res.push_back(curr->data);
            curr=curr->left;
        }
        else{
            node* prev = curr->right;
            while(prev->left!=NULL && prev->left!=curr){
                prev=prev->left;
            }
            if(prev->left==NULL){
                res.push_back(curr->data);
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
    LevelOrderTraversal(root); 
    return 0;
}