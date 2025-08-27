//************************************************************************
// Description: Red black tree implementation. See RedBlackTree.h
//              for the Red Black Tree definition
//************************************************************************

//include the relevant header file
//----
#include "RedBlackTree.h"

using namespace std;

//*******************************************************************
//constructor
RedBlackTree::RedBlackTree() 
{
	//----
    root= nullptr;
}

//*******************************************************************
//destructor
RedBlackTree::~RedBlackTree()
{
	//----
    // kept getting this issue where the The number of nodes deleted: " would repeat itslef, this ensured that it only happened once. 
    if (root != nullptr ) {
    int nodeSize = deleteNode(root);
	cout << "The number of nodes deleted: " << nodeSize << endl;
    }
}

//**************************************************************
//Accessor for the root of the red-black tree

//write your own code according to red-black tree definition
//----

Node* RedBlackTree::getRoot()
{
    return root;
}

//*******************************************************************
//delete the sub-tree rooted at 'node' and return number of nodes deleted
//This should be defined as a recursive function

//write your own code according to red-black tree definition
//----
int RedBlackTree::deleteNode(Node* node)
{
if (node == nullptr) {
        return 0;
    }

    int leftDeleted = deleteNode(node->leftChild);
    int rightDeleted = deleteNode(node->rightChild);

    // Deletes the current node
    delete node;

    // Set the root pointer to nullptr after deletion
    root = nullptr;
    return 1 + leftDeleted + rightDeleted; //this helps then determine the nodeSize for the destructor
}
//****************************************************************
//This is the general BST insertion operation.
//It does not care about the color of the newly added node.

//write your own code according to red-black tree definition
//----
void RedBlackTree::insertNode(Node *node) {
    Node* y = nullptr;
    Node* x = root;
    //moves to find the right place to place the node 
    while (x != nullptr) {
        y = x;
        if (compareNodes(x, to_string(node->vin) + node->model + node->make) > 0) {
            x = x->leftChild;
        } else {
            x = x->rightChild;
        }
    }
    // this sets the parent of node to y for all the other functions that will rely on this 
    node->parent = y;
    if (y == nullptr) {
        root = node;
    
    } 
    else if (compareNodes(y, to_string(node->vin) + node->model + node->make) > 0) {
        y->leftChild = node;
    
    } else {
        y->rightChild = node;
    }
}


//*******************************************************************
//At beginning, each newly added node will always be RED,
//this may violate the red-black tree property #4. fixUp()
//function will restore the property.

//write your own code according to red-black tree definition
//----
void RedBlackTree::fixUp(Node *node) {
    while ( node != root && node->parent->color == "RED") {
        
        if (node->parent == node->parent->parent->leftChild) {
            Node* y = node->parent->parent->rightChild;
            //case 1 
            
            if (y && y->color == "RED") {
                node->parent->color = "BLACK";
                y->color = "BLACK";
                node->parent->parent->color = "RED";
                node = node->parent->parent;
            }
            else {
                //case 2 
                if (node == node->parent->rightChild){  
                    node = node->parent;
                    leftRotate(node);
                    }
                //case 3 
                node->parent->color = "BLACK";

                node->parent->parent->color = "RED";

                rightRotate(node->parent->parent);
            }
        } 
        else {
            Node* y = node->parent->parent->leftChild;
            if (y && y->color == "RED") 
            
            {    //case 1 
                node->parent->color = "BLACK";
                y->color = "BLACK";
                node->parent->parent->color = "RED";
                node = node->parent->parent;
            } else {
            if (node == node->parent->leftChild) { 
                    node = node->parent;
                    rightRotate(node);
                    }   //case 2 
                node->parent->color = "BLACK";
                node->parent->parent->color = "RED";
                leftRotate(node->parent->parent);
                //case 3 
            }
        }
    }
    root->color = "BLACK";
}


//*****************************************************
//This function print the pre-order traversal of the
//subtree rooted at 'node'.It's a recursive function

//write your own code according to red-black tree definition
//----
void RedBlackTree::preOrderTraversal(Node *node){
if (node != nullptr) {
        print(node);
        preOrderTraversal(node->leftChild);
        preOrderTraversal(node->rightChild);
    }
}


//**************************************************
//This function print the in-order traversal of the
//subtree rooted at 'node'.It's a recursive function

//write your own code according to red-black tree definition
//----
void RedBlackTree::inorderTraversal(Node *node) {
    if (node != nullptr) {
        inorderTraversal(node->leftChild);
        print(node);
        inorderTraversal(node->rightChild);
    }
}


//**************************************************
//This function print the post-order traversal of the
//subtree rooted at 'node'.It's a recursive function

//write your own code according to red-black tree definition
//----
void RedBlackTree::postOrderTraversal(Node *node) {
if (node != nullptr) {
    postOrderTraversal(node->leftChild);
    postOrderTraversal(node->rightChild);
    print(node);
    }
}

//**************************************************************
//This function returns a pointer points to the minimum node from
//the current sub-tree rooted at 'node'. It should be designed as
//a recursive function

//write your own code according to red-black tree definition
//----
Node* RedBlackTree::findMinimumNode(Node* node) {
    // Base case: If the node is null, return null
    if (node == nullptr) {
        return nullptr;
    }
    
    // Base case: If the left child is null, this node is the minimum
    if (node->leftChild == nullptr) {
        return node;
    }
    
    // Recursively find the minimum node in the left subtree
    return findMinimumNode(node->leftChild);
}
//**************************************************************
//This function returns a pointer points to the maximum node from
//the current sub-tree rooted at 'node'. It should be designed as
//a recursive function

//write your own code according to red-black tree definition
//----
Node* RedBlackTree::findMaximumNode(Node* node) {
    // Base case: If the node is null, return null
    if (node == nullptr) {
        return nullptr;
    }
    
    // Base case: If the left child is null, this node is the minimum
    if (node->rightChild == nullptr) {
        return node;
    }
    
    // Recursively find the minimum node in the left subtree
    return findMaximumNode(node->rightChild);
}

//**************************************************************
//This function search the tree for a given key of a Car
//Note: key is the combination of vin, model and make of the Car
//It returns a pointer points to the node if founded; otherwise it returns NULL

//write your own code according to red-black tree definition
//----
Node* RedBlackTree::treeSearch(int vin, string model, string make){
        // Start searching from the root
    Node* current = root;

    // Combine the vin, model, and make to form the key
    string key = to_string(vin) + model + make;

    // Traverse the tree until you find the node or reach a leaf node
    while (current != nullptr) {
        // Extract the key of the current node
        string currentNodeKey = to_string(current->vin) + current->model + current->make;

        // Compare the keys
        if (key == currentNodeKey) {
            // Node found, print the result and return the pointer to the node
            cout << left 
            << setw(8) <<  vin   << setw(12) <<  model  << setw(12) <<  make  << setw(10) 
            << " is FOUND." << endl;
            return current;
        } else if (key < currentNodeKey) {
            // If the key is less than the current node's key, go left
            current = current->leftChild;
        } else {
            // If the key is greater than the current node's key, go right
            current = current->rightChild;
        }
    }

    // Node not found, print the result and return nullptr
        cout << left 
        << setw(8) <<  vin   << setw(12) <<  model  << setw(12) <<  make  << setw(10) 
        << " is NOT FOUND." << endl;    return nullptr;
}

//****************************************************
//This function left-rotate the BST rooted at 'node'

//write your own code according to red-black tree definition
//----

void RedBlackTree::leftRotate(Node *node) {
    // Store the right  child of the input node in 'y'
    Node *y = node->rightChild;
    
    // Perform the left rotation by updating the pointers
    node->rightChild = y->leftChild;
    if (y->leftChild != nullptr)
        y->leftChild->parent = node;
    y->parent = node->parent;
    if (node->parent == nullptr)
        root = y;
    else if (node == node->parent->leftChild)
        node->parent->leftChild = y;
    else
        node->parent->rightChild = y;

    // Changes the y and node pointers accordingly
    y->leftChild = node;
    node->parent = y;
}

//***************************************************
//This function right-rotate the BST rooted at 'node'

//write your own code according to red-black tree definition
//----

void RedBlackTree::rightRotate(Node *node) {
    Node *y = node->leftChild;

    //performs the right rotation by updating all the pointers 
    node->leftChild = y->rightChild;
    if (y->rightChild != nullptr)
        y->rightChild->parent = node;
    y->parent = node->parent;

    //changes the node of the tree 
    if (node->parent == nullptr)
        root = y;
    else if (node == node->parent->rightChild)
        node->parent->rightChild = y;
    else
        node->parent->leftChild = y;

    y->rightChild = node;
    node->parent = y;
}
//**************************************************************
//This function finds the predecessor of the given 'node'
//it prints the relevant predecessor info. on screen and also
//return a pointer that points to the predecessor

//write your own code according to red-black tree definition
//----
Node* RedBlackTree::findPredecessorNode(Node *node) {  
    if (node == NULL) {
        return NULL;
    }
    if (node ->leftChild != NULL){
        cout <<"Its Predecessor is: " << endl;
        print(findMaximumNode(node->leftChild));
        return findMaximumNode(node->leftChild);
    }

    Node* y = node->parent;
    while ((y != NULL) && (node == y->leftChild))
    {
        node = y;
        y = y->parent;
        /* code */
    }
    
    if (y != NULL) {
        cout <<"Its Predecessor is: " << endl;
        print(y);
        return y;
    }
    return nullptr;
}

//**************************************************************
//This function finds the successor of the given 'node'
//it prints the relevant successor info. on screen and also return
//a pointer that points to the successor node

//write your own code according to red-black tree definition
//----
Node* RedBlackTree::findSuccessorNode(Node *node) {
    // If the input node is nullptr, return the nullptr
    if (node == nullptr) {
        return nullptr;
    }

    // If the input node has a right child, find the minimum node in its right subtree
    if (node->rightChild != nullptr) {
        cout << "Its Successor is: " << endl;
        print(findMinimumNode(node->rightChild));
        return findMinimumNode(node->rightChild);
    }

    // If the input node has no right child, traverse up the tree to find the first ancestor
    Node* y = node->parent;
    while ((y != nullptr) && (node == y->rightChild)) {
        node = y;
        y = y->parent;
    }

    // If such an ancestor is found, print its info and return it
    if (y != nullptr) {
        cout << "Its Successor is: " << endl;
        print(y);
        return y;
    }

    // If no successor is found, return nullptr
    return nullptr;
}
//****************************************************************
//This function find the minimum node of the entire red-black tree
//It print out the minimum node info. on screen if tree is not empty
//or print Tree is empty. No Minimum. message on screen.

//write your own code according to red-black tree definition
//----

void RedBlackTree::treeMinimum() {
    Node* minNode = findMinimumNode(getRoot());
    if (minNode != nullptr) {
         // Print the details of the minimum node
    cout << "The MINIMUM is:" << endl;
    print(minNode);
    } else {
    cout << "tree is empty" << endl;
    }
}

//**************************************************************
//This function find the maximum node of the entire red-black tree
//It print out the maximum node info. on screen if tree is not empty
//or print Tree is empty. No Maximum. message on screen.

//write your own code according to red-black tree definition
//----
void RedBlackTree::treeMaximum()  {
    Node* maxNode = findMaximumNode(getRoot());
    if (maxNode != nullptr) {
         // Print the details of the maximum node
    cout << "The MAXIMUM is:" << endl;
    print(maxNode);
    } else {
    cout << "tree is empty" << endl; //otherwise prints an empty tree 
    }
}
//****************************************************************************
//This function print out the pre-order traversal of the entire red-black tree

//write your own code according to red-black tree definition
//----
void RedBlackTree::treePreorder(){
    //first checks that there is actually a tree and then if there is one it calls preOrderTraversal(root); starting at the root
    if (root == nullptr) {
        cout << "Tree is empty" << endl;
    } else {
        preOrderTraversal(root);
    }
}

//***************************************************************************
//This function print out the in-order traversal of the entire red-black tree

//write your own code according to red-black tree definition
//----
void RedBlackTree::treeInorder(){
        //first checks that there is actually a tree and then if there is one it calls inorderTraversal(root); starting at the root

    if (root == nullptr) {
        cout << "Tree is empty" << endl;
    } else {
        inorderTraversal(root);
    }
}

//*****************************************************************************
//This function print out the post-order traversal of the entire red-black tree

//write your own code according to red-black tree definition
//----
void RedBlackTree::treePostorder(){
    //first checks that there is actually a tree and then if there is one it calls postOrderTraversal(root) starting at the root
    if (root == nullptr) {
        cout << "Tree is empty" << endl;
    } else {
        postOrderTraversal(root);
    }
}
//******************************************************************
//Given a Car key, this function first check whether the
//Car is inside the tree or not, if it is inside, it will print
//its predecessor info. on screen, if not, it print an error message

//write your own code according to red-black tree definition
//----
void RedBlackTree::treePredecessor(int vin, string model, string make){
 Node* node = treeSearch(vin, model, make);
    if (node == nullptr) {
        // Node not found, no predecessor exists
        cout << "Its Predecessor does NOT EXIST" << endl;
    } else {
        // Node found, find its predecessor node
        Node* predecessor = findPredecessorNode(node);
        if (predecessor == nullptr) {
            // Predecessor not found
            cout << "Its Predecessor does NOT EXIST" << endl;
        }
    }

}
//******************************************************************
//Given a Car key, this function first check whether the
//Car is inside the tree or not, if it is inside, it will print
//its successor info. on screen, if not, it print an error message

//write your own code according to red-black tree definition
//----
void RedBlackTree::treeSucessor(int vin, string model, string make){
 Node* node = treeSearch(vin, model, make);
    if (node == nullptr) {
        // Node not found, no predecessor exists
        cout << "Its Successor does NOT EXIST" << endl;
    } else {
        // Node found, find its predecessor node
        Node* predecessor = findSuccessorNode(node);
        if (predecessor == nullptr) {
            // Predecessor not found
            cout << "Its Successor does NOT EXIST" << endl;
        }
    }

}

//**************************************************************
//This function create a node from the given info., then insert
//the node inside the red-black tree. Note: at beginning, the newly
//added node should always be 'RED'

//write your own code according to red-black tree definition
//----
void RedBlackTree::treeInsert(int vin, string model, string make, double price) {
    Node* newNode = new Node();
    newNode->vin = vin;
    newNode->model = model;
    newNode->make = make;
    newNode->price = price;
    newNode->color = "RED"; // New node is always red
    newNode->leftChild = nullptr;
    newNode->rightChild = nullptr;

//now that I have created the object I wil call InsertNode and FixUp seperatly 
insertNode( newNode);
fixUp (newNode);
}

//******************************************************************
//Given a 'node', this function prints all the node information on screen
void RedBlackTree::print(Node *node)
{
      cout << left;
      cout << setw(8)  << node->vin
           << setw(12) << node->model
           << setw(12) << node->make
           << setw(10) << fixed << setprecision(2) << node->price;
      cout << right << setw(7) << node->color << endl;
}

//**************************************************************
//Given a Node 'node1', this function compares it with another
//node's key.
//key is a string combination of vin + model + make
//It returns a negative number if in alphabetical order, key2 is
//in front of 'node1'; otherwise it returns a positive number

//write your own code according to red-black tree definition
//----
int RedBlackTree::compareNodes(Node *node, string key) {
    
    string nodeKey = to_string(node->vin) + node->model + node->make;
    if (nodeKey < key) {
        return -1; // -1 is a negative number, so I think it whould be fine
    } else (nodeKey > key);
        return 1; // 1 is a positive number so I think this also should be fine

}