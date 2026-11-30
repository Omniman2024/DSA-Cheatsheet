#include <iostream>

using namespace std;

class TrieNode{
    public:
        char data;
        TrieNode* children[26]; // possible children are all the letters (26)
        bool isTerminal; // to check if the node is terminal 

        TrieNode(char ch){
            data = ch;
            for(int i = 0; i < 26; i++){
                children[i] = NULL;
            }
            isTerminal = false;
        }
};

class Trie{
    public: 
        TrieNode* root;

        Trie(){
            root = new TrieNode('\0');
        }

        void insertUtil(TrieNode* root, string word){
            if(word.length()==0){
                root->isTerminal = true;
                return;
            }
            int index = word[0] - 'A';
            TrieNode* child;
            if(root->children[index]!=NULL){
                child = root->children[index];
            }
            else{
                child = new TrieNode(word[0]);
                root->children[index] = child;
            }
            insertUtil(child, word.substr(1)); // substr(1) passes the remaining string except the first character 
            // alternatively can use a pointer index approach instead of .substr()
        }

        void insertWord(string word){
            insertUtil(root,word);
        }








        bool searchUtil(TrieNode* root, string word){
            if(word.length()==0){
                return root->isTerminal;
            }
            int index = word[0] - 'A';
            TrieNode* child;
            if(root->children[index]!=NULL){
                child = root->children[index];
            }
            else{
                return false;
            }
            return searchUtil(child, word.substr(1));
        }

        bool searchWord(string word){
            return searchUtil(root, word);
        } 






        bool startsWith(string prefix) {
            TrieNode* curr = root;
            for (int i = 0; i < prefix.length(); i++) {
                int index = prefix[i] - 'a'; 
                if (curr->children[index] == NULL) {
                    return false;
                }
                curr = curr->children[index];
            }
            return true;
        }


        



        // Helper function to check if a node has any active children
        bool hasNoChildren(TrieNode* node) {
            for (int i = 0; i < 26; i++) {
                if (node->children[i] != NULL) {
                    return false; 
                }
            }
            return true;
        }
        // Returns true if the parent node should delete this child node
        bool removeUtil(TrieNode* root, string word) {
            // Base Case: We reached the end of the word
            if (word.length() == 0) {
                if (root->isTerminal) {
                    root->isTerminal = false; // Unmark it as a word end
                    // If it has no children, it's safe for the parent to delete it
                    return hasNoChildren(root); 
                }
                return false;
            }
            int index = word[0] - 'A';
            if (root->children[index] == NULL) {
                return false;
            }
            // Post-Order Step: Recurse down to the bottom first
            bool shouldDeleteChild = removeUtil(root->children[index], word.substr(1));
            // On the way back UP the call stack, delete if safe
            if (shouldDeleteChild) {
                delete root->children[index];     
                root->children[index] = NULL;     
                // Check if the CURRENT root node can also be deleted by its parent
                return (!root->isTerminal && hasNoChildren(root));
            }
            return false;
        }
        void removeWord(string word) {
            removeUtil(root, word);
        }







        int countDistinctSubstrings(string s) {
            int distinctCount = 0;
            int n = s.length();
            for (int i = 0; i < n; i++) {
                TrieNode* curr = root;
                for (int j = i; j < n; j++) {
                    int index = s[j] - 'a'; 
                    if (curr->children[index] == NULL) {
                        curr->children[index] = new TrieNode(s[j]);
                        distinctCount++; 
                    }
                    curr = curr->children[index];
                }
            }
            return distinctCount + 1;
        }
};