#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
using namespace std;

//this is a class that represetns the individual nodes of the tree
class AVLNode {
public:
    string name;
    int id;
    int balanceFactor;
    AVLNode* leftChild;
    AVLNode* rightChild;

    //constructor that initializes balance factor to 0, and left and right children to nullptr
    AVLNode(const string& name, int id) : name(name), id(id), balanceFactor(0), leftChild(nullptr), rightChild(nullptr) {}

    //destructor
    ~AVLNode() {
        delete leftChild;
        delete rightChild;
    }
};


//the actual class that represents the tree
class AVLTree{
public:
//private:
    AVLNode* root;
    int totalNodes;


    //function that rotates the tree left
    AVLNode* rotateLeft(AVLNode* node){
        AVLNode* newRoot = node->rightChild;
        node->rightChild = newRoot->leftChild;
        newRoot->leftChild = node;
        return newRoot;
    }

    //function that rotates the tree right
    AVLNode* rotateRight(AVLNode* node){
        AVLNode* newRoot = node->leftChild;
        node->leftChild = newRoot->rightChild;
        newRoot->rightChild = node;
        return newRoot;
    }

    //function that rotates the tree left then right
    AVLNode* rotateRightLeft(AVLNode* node){
        node->rightChild = rotateRight(node->rightChild);
        return rotateLeft(node);
    }

    //function that rotates the tree right then left
    AVLNode* rotateLeftRight(AVLNode* node){
        node->leftChild = rotateLeft(node->leftChild);
        return rotateRight(node);
    }

    //function that returns the height of the tree recursively
    int getHeight(AVLNode* node){
        if (!node) return 0;
        return 1 + max(getHeight(node->leftChild), getHeight(node->rightChild));
    }

    //function that returns the balance factor of a node and it calls the getHeight function to get the heights to calculate the balance factor
    int getBalanceFactor(AVLNode* node){
        if (!node) return 0; //probably not needed, but scared to test without it lol
        return getHeight(node->leftChild) - getHeight(node->rightChild);
    }


    //function that inserts a node into the tree
    AVLNode* insertNode(AVLNode* node, const string& name, int id){
        //this if statemnt is the base case, it's only activated when the node is null, which means we've reached the end of the tree
        //the next set of if statements make sure that we insert the node in the correct location
        if (!node) {
            cout << "successful" << endl;
            totalNodes++;
            return new AVLNode(name, id);
        }

        if (id < node->id){
            node->leftChild = insertNode(node->leftChild, name, id);
        }else if (id > node->id){
            node->rightChild = insertNode(node->rightChild, name, id);
        } else {
            cout << "unsuccessful" << endl;
            return node;
        }

        node->balanceFactor = getBalanceFactor(node);
        //borrowed inspiration from chat gpt and the internet for the next set of if statements/functions
        if (node->balanceFactor > 1 && id < node->leftChild->id){
            return rotateRight(node);
        }
        if (node->balanceFactor < -1 && id > node->rightChild->id){
            return rotateLeft(node);
        }
        if (node->balanceFactor > 1 && id > node->leftChild->id){
            return rotateLeftRight(node);
        }
        if (node->balanceFactor < -1 && id < node->rightChild->id){
            return rotateRightLeft(node);
        }

        return node;
    }

    void inOrderTraversal(AVLNode* node, vector<AVLNode*>& nodes){ //goes through the avl tree in order
        if (!node) return;
        inOrderTraversal(node->leftChild, nodes);
        nodes.push_back(node);
        inOrderTraversal(node->rightChild, nodes);
    }

    void preOrderTraversal(AVLNode* node, vector<AVLNode*>& nodes){
        if (!node) return;
        nodes.push_back(node);
        preOrderTraversal(node->leftChild, nodes);
        preOrderTraversal(node->rightChild, nodes);
    }

    void postOrderTraversal(AVLNode* node, vector<AVLNode*>& nodes){
        if (!node) return;
        postOrderTraversal(node->leftChild, nodes);
        postOrderTraversal(node->rightChild, nodes);
        nodes.push_back(node);
    }

    AVLNode* findMinNode(AVLNode* node){
        while (node->leftChild) node = node->leftChild;
        return node;
    }

    AVLNode* deleteNode(AVLNode* node, int id){
        if (!node) return nullptr;
        //this function deletes but doesn't rebalance the tree
        if(id < node->id){
            node->leftChild = deleteNode(node->leftChild, id);
        }else if (id > node->id){
            node->rightChild = deleteNode(node->rightChild, id);
        } else{
            totalNodes--;
            if (!node->leftChild) {
                AVLNode* temp = node->rightChild;
                node->rightChild = nullptr;
                delete node;
                return temp;
            }
            if (!node->rightChild) {
                AVLNode* temp = node->leftChild;
                node->leftChild = nullptr;
                delete node;
                return temp;
            }

            AVLNode* temp = findMinNode(node->rightChild);
            node->id= temp->id;
            node->name =temp->name;
            node->rightChild = deleteNode(node->rightChild, temp->id);
        }
        return node;
    }

    AVLNode* deleteNodeInOrder(AVLNode* node, int index){
        vector<AVLNode*> nodes;
        inOrderTraversal(root, nodes);
        if(index >= nodes.size()){
            cout << "unsuccessful" << endl;
            return node;
        }
        cout<< "successful" << endl;
        return deleteNode(root, nodes[index]->id);
    }

//public:
    AVLTree():root(nullptr), totalNodes(0) {}
    ~AVLTree(){
        delete root;
    }

    void insert(const string& name, int id) {
        //insert a node into the tree but also take in the old root as the node to insert from as well as update the root
        //it always updates the root since the insertNode function returns the new root after recursively balancing the tree
        root = insertNode(root, name, id);
    }

    //removes a node by id using the bool idExists function to check if the id exists in the tree
    void remove(int id){
        if (idExists(root, id)) {
            cout <<"successful" << endl;
            root= deleteNode(root, id);
        } else {
            cout << "unsuccessful" << endl;
        }
    }
     //removes a node in order but reassigns the root to the new root after the node is deleted
    void removeInOrder(int index){
        root = deleteNodeInOrder(root, index);
    }
    //print the code in order using the traversal functions
    //these just format the outputs correctly
    void  printInOrder() {
        vector<AVLNode*> nodes;
        inOrderTraversal(root, nodes);
        for(size_t i = 0; i <nodes.size(); ++i){
            if (i != 0) cout << ", ";
            cout <<nodes[i]->name;
        }
        cout <<endl;
    }

    void printPreOrder(){
        vector<AVLNode*> nodes;
        preOrderTraversal(root, nodes);
        for (size_t i= 0; i < nodes.size(); ++i) {
            if (i != 0) cout << ", ";
            cout << nodes[i]->name;
        }
        cout<<endl;
    }

    void printPostOrder(){
        vector<AVLNode*> nodes;
        postOrderTraversal(root, nodes);
        for (size_t i = 0; i < nodes.size(); ++i) {
            if (i != 0) cout << ", ";
            cout << nodes[i]->name;
        }
        cout << endl;
    }
    //uses a getter to print the height (level)
    void printHeight(){
        cout << getHeight(root) << endl;
    }
    //searches for a node by id. it uses the recuersive searchById function to do so but this just handles the output and things
    bool searchById(int id){
        AVLNode* node = searchById(root, id);
        if (node) {
            cout << node->name << endl;
            return true;
        } else {
            cout << "unsuccessful" << endl;
            return false;
        }
    }
    //searches for a node by name
    bool searchByName(const string& name){
        vector<AVLNode*> nodes;
        preOrderTraversal(root, nodes);
        bool found = false;
        for (const auto& node : nodes) {
            if (node->name == name) {
                cout << setw(8) << setfill('0') << node->id << endl;
                found = true;
            }
        }
        if (!found) cout << "unsuccessful" << endl;
        return found;
    }
    //checks if the id exists in the tree
    bool idExists(AVLNode* node, int id){
        if (!node) return false;
        if (node->id == id) return true;
        return idExists(node->leftChild, id) || idExists(node->rightChild, id);
    }
    // searches for a node by id recursively
    //it's like a helper function for the searchById function with just the id paramater.
    AVLNode* searchById(AVLNode* node, int id){
        if (!node || node->id == id) return node;
        if (id < node->id) return searchById(node->leftChild, id);
        return searchById(node->rightChild, id);
    }
};
//is the id valid based on the constraints?
bool isValidId(const string& id){
    if (id.length() != 8) return false;
    return all_of(id.begin(), id.end(), ::isdigit);
}
//checks if the name is valid based on the given constraints
bool isValidName(const string& name){
    return all_of(name.begin(), name.end(), [](char c) { return isalpha(c) || isspace(c); });
}
//checks if the index is valid
bool isValidIndex(const string& index){
    return all_of(index.begin(), index.end(), ::isdigit);
}
//function that processes the commands
void processCommand(const string& command, AVLTree& tree){
    auto index=command.find(' ');
    auto function= command.substr(0,index);
    auto args =command.substr(index + 1);

    if (function == "insert") {
        auto nameEnd = args.find('\"',1);
        auto name = args.substr(1, nameEnd - 1);
        auto id = args.substr(nameEnd + 2);
        if (isValidId(id) && isValidName(name)) {
            tree.insert(name, stoi(id));
        }else{
            cout << "unsuccessful" << endl;
        }
    }else if(function == "remove") {
        if (isValidId(args)) {
            tree.remove(stoi(args));
        } else {
            cout << "unsuccessful" << endl;
        }
    }else if (function == "search") {
        if (args[0] == '\"') {
            auto name = args.substr(1, args.length() - 2);
            if (isValidName(name)) {
                tree.searchByName(name);
            } else {
                cout << "unsuccessful" << endl;
            }
        } else {
            if (isValidId(args)) {
                tree.searchById(stoi(args));
            } else {
                cout << "unsuccessful" << endl;
            }
        }
    } else if (function == "printInorder") {
        tree.printInOrder();
    } else if (function == "printPreorder") {
        tree.printPreOrder();
    } else if (function == "printPostorder") {
        tree.printPostOrder();
    } else if (function == "printLevelCount") {
        tree.printHeight();
    } else if (function == "removeInorder") {
        if (isValidIndex(args)) {
            tree.removeInOrder(stoi(args));
        } else {
            cout << "unsuccessful" << endl;
        }
    }
}

int main() {
    AVLTree tree;
    int commandCount;
    cin >> commandCount;
    cin.ignore();
    for (int i = 0; i < commandCount+1; ++i) {
        string command;
        getline(cin, command);
        processCommand(command, tree);
    }
    return 0;
}