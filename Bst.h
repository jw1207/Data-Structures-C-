#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED


    /**
     * @class Bst
     * @brief  Template-based Binary Search Tree (BST) implementation
     *
     * The Bst class provides functionality to store, insert, search,
     * and traverse data in a binary search tree. It supports copy construction,
     * assignment, and proper memory management via the Rule of Three.
     *
     * This class template can be used with any data type that supports
     * comparison operators (<, >, ==).
     *
     * @param T  Data type stored in the BST.
     *
     * @author Justin
     * @version 01
     * @date 27/10/2025 Justin, Created and documented
     *
     * @bug Tree balancing not supported (unbalanced trees may affect performance)
     * @todo Implement balancing (AVL or Red-Black Tree) for efficiency
     */


template <class T>
class Bst
{
public:
    /**
    * @brief Default constructor initializes an empty tree
    * @return void
    */
    Bst();
    /**
    * @brief Destructor deallocates all nodes in the tree
    * @return void
    */
    ~Bst();
    /**
    * @brief Copy constructor performs deep copy of another tree
    * @param otherBst Reference to the source Bst object
    */
    Bst(const Bst& otherBst);
    /**
    * @brief Assignment operator performs deep copy and replaces current contents
    * @param otherBst Reference to the source Bst object
    * @return Bst<T>& Reference to the updated Bst object
    */
    Bst& operator = (const Bst& otherBst);
    /**
    * @brief Inserts a new data item into the tree
    * @param NewData Value to be inserted
    * @pre Comparison operators must be defined for type T
    * @post The BST will contain the new data unless it is a duplicate
    */
    void Insert(const T& NewData);
    /**
    * @brief Searches for a data item in the tree
    * @param NewData Value to search for
    * @return bool True if data found, false otherwise
    */
    bool Search(const T& NewData)const;
    /**
    * @brief Performs in-order traversal and prints data
    * @return void
    */
    void inOrderTraversal(void(*traverseFunc)(const T&, void*), void* secFunc) const;
    /**
    * @brief Performs pre-order traversal and prints data
    * @return void
    */
    void preOrderTraversal(void(*traverseFunc)(const T&, void*), void* secFunc) const;
    /**
    * @brief Performs post-order traversal and prints data
    * @return void
    */
    void postOrderTraversal(void(*traverseFunc)(const T&, void*), void* secFunc) const;

private:
    struct Node
    {
        /// @brief Stores the data for this node
        T data;
        /// @brief Pointer to the left child node
        Node* LeftLink;
        /// @brief Pointer to the right child node
        Node* RightLink;
        int height;
    };

    /// @brief Root pointer of the binary search tree
    Node * root;
    /**
    * @brief Recursively deletes all nodes in the tree
    * @param node Pointer to current node
    * @return void
    */
    void DeleteTree(Node* node);
    /**
    * @brief Helper method for recursive insertion
    * @param startNode Current node reference
    * @param NewData Data to insert
    * @return void
    */
    void Insert(Node*& startNode, const T& NewData);
    /**
    * @brief Helper method for recursive search
    * @param node Current node pointer
    * @param NewData Value to search for
    * @return bool True if found, false otherwise
    */
    bool Search(Node* node, const T& NewData) const;
    /**
    * @brief Helper method for recursive in-order traversal
    * @param node Current node pointer
    * @return void
    */
    void inOrderTraversal(Node* node, void(*traverseFunc)(const T&, void*), void* secFunc) const;
    /**
    * @brief Helper method for recursive pre-order traversal
    * @param node Current node pointer
    * @return void
    */
    void preOrderTraversal(Node* node, void(*traverseFunc)(const T&, void*), void* secFunc) const;
    /**
    * @brief Helper method for recursive post-order traversal
    * @param node Current node pointer
    * @return void
    */
    void postOrderTraversal(Node* node, void(*traverseFunc)(const T&, void*), void* secFunc) const;
    /**
    * @brief Creates a deep copy of another tree node recursively
    * @param otherNode Pointer to node in the source tree
    * @return NewNode<T>* Pointer to new copied node
    */
    Node* Copy(const Node* otherNode);

};
//Default Constructor
template <class T>
Bst<T>::Bst()
{
    root = nullptr;
}
// Destructor
template <class T>
Bst<T>::~Bst()
{
   DeleteTree(root);
   root = nullptr;
}
//Copy Constructor
template <class T>
Bst<T>::Bst(const Bst& otherBst)
{
    root = nullptr;
    root = Copy(otherBst.root);
}
//Copy Method
template <class T>
typename Bst<T>::Node* Bst<T>::Copy(const Node* otherNode)
{
    if(otherNode == nullptr)
    {
        return nullptr;
    }
    Node* newNode = new Node;
    newNode->data = otherNode -> data;

    newNode -> LeftLink = Copy(otherNode -> LeftLink);
    newNode -> RightLink = Copy(otherNode -> RightLink);

    return newNode;
}
// Assignment operator overload
template<class T>
Bst<T>& Bst<T>::operator = (const Bst& otherBst)
{
    if(this != &otherBst)
    {
        DeleteTree(root);
        root = Copy(otherBst.root);
    }
    return *this;
}
//Public Insert method (Takes in an input)
template <class T>
void Bst<T>::Insert(const T& NewData)
{
    Insert(root, NewData);
}
//Public Search method  (Takes in an input)
template <class T>
bool Bst<T>::Search(const T& NewData) const
{
    return Search(root, NewData);
}
//Public Traversal Methods
template <class T>
void Bst<T>::inOrderTraversal(void(*traverseFunc)(const T&, void*), void* secFunc) const
{
    inOrderTraversal(root, traverseFunc, secFunc);
}

template <class T>
void Bst<T>::preOrderTraversal(void(*traverseFunc)(const T&, void*), void* secFunc) const
{
    preOrderTraversal(root, traverseFunc, secFunc);
}

template <class T>
void Bst<T>::postOrderTraversal(void(*traverseFunc)(const T&, void*), void* secFunc) const
{
    postOrderTraversal(root, traverseFunc, secFunc);
}
// Delete Tree private method (Used in conjuncture with destructor)
template <class T>
void Bst<T>::DeleteTree(Node* node)
{
    if (node == nullptr)
    {
        return;
    }
    DeleteTree(node ->LeftLink);
    DeleteTree(node -> RightLink);
    delete node;
}
//Private insert method (Recursion)
template <class T>
void Bst<T>::Insert(Node*& startNode, const T& NewData)
{

    if (startNode == nullptr)
    {
        Node * newNode =  new Node;

        newNode->data = NewData;
        newNode->LeftLink = nullptr;
        newNode->RightLink = nullptr;

        startNode = newNode;
        return;
    }
    else
    {
    if(startNode->data == NewData)
    {
        return;
    }
    else if (startNode ->data > NewData)
    {
        Insert(startNode ->LeftLink, NewData);
    }
    else
    {
        Insert(startNode ->RightLink, NewData);
    }
    }
}
//Private Search method (Recursion)
template <class T>
bool Bst<T>::Search(Node * node, const T& NewData) const
{
    if(node == nullptr)
    {
        return false;
    }
    if(node -> data == NewData)
    {
        return true;
    }
    if(NewData < node->data)
    {
        return Search(node->LeftLink, NewData);
    }
    else
    {
        return Search(node->RightLink, NewData);
    }
}
//Traversal private methods (Recursion)
template <class T>
void Bst<T>::inOrderTraversal(Node* node, void(*traverseFunc)(const T&, void*), void* secFunc) const
{
    if (node != nullptr)
    {
        inOrderTraversal(node->LeftLink, traverseFunc, secFunc);
        traverseFunc(node -> data, secFunc);
        inOrderTraversal(node->RightLink, traverseFunc, secFunc);
    }
}

template <class T>
void Bst<T>::preOrderTraversal(Node* node, void(*traverseFunc)(const T&, void*), void* secFunc) const
{
    if(node != nullptr)
    {
        traverseFunc(node -> data, secFunc);
        preOrderTraversal(node->LeftLink, traverseFunc, secFunc);
        preOrderTraversal(node->RightLink, traverseFunc, secFunc);
    }
}

template <class T>
void Bst<T>::postOrderTraversal(Node* node, void(*traverseFunc)(const T&, void*), void* secFunc) const
{
    if(node != nullptr)
    {
        postOrderTraversal(node -> LeftLink, traverseFunc, secFunc);
        postOrderTraversal(node -> RightLink, traverseFunc, secFunc);
        traverseFunc(node -> data, secFunc);
    }
}
//    /**
//     * @class Bst
//     * @brief  Template-based Binary Search Tree (BST) implementation with AVL balancing
//     *
//     * The Bst class provides functionality to store, insert, search,
//     * and traverse data in a binary search tree. It supports copy construction,
//     * assignment, and proper memory management via the Rule of Three.
//     *
//     * This class implements self-balancing using the AVL algorithm
//     * to ensure logarithmic performance for insertions and lookups.
//     *
//     * This class template can be used with any data type that supports
//     * comparison operators (<, >, ==).
//     *
//     * @tparam T Data type stored in the BST
//     *
//     * @author Justin
//     * @version 02
//     * @date 09/11/2025 Justin, Updated with AVL balancing and documentation
//     *
//     * @bug Balancing not verified for duplicate insertions
//     * @todo Add iterative traversal for non-recursive operations
//     */
//
//template <class T>
//class Bst
//{
//public:
//    /**
//    * @brief Default constructor initializes an empty tree
//    * @return void
//    */
//    Bst();
//    /**
//    * @brief Destructor deallocates all nodes in the tree
//    * @return void
//    */
//    ~Bst();
//    /**
//    * @brief Copy constructor performs deep copy of another tree
//    * @param otherBst Reference to the source Bst object
//    */
//    Bst(const Bst& otherBst);
//    /**
//    * @brief Assignment operator performs deep copy and replaces current contents
//    *
//    * @param otherBst Reference to the source Bst object
//    *
//    * @return Bst<T>& Reference to the updated Bst object
//    */
//    Bst& operator = (const Bst& otherBst);
//    /**
//    * @brief Inserts a new data item into the tree
//    *
//    * The insertion is performed recursively, ensuring AVL balance is maintained.
//    *
//    * @param NewData Value to be inserted
//    * @pre Comparison operators must be defined for type T
//    * @post The BST will contain the new data unless it is a duplicate
//    */
//    void Insert(const T& NewData);
//    /**
//    * @brief Searches for a data item in the tree
//    *
//    * Performs a recursive binary search on the tree.
//    *
//    * @param NewData Value to search for
//    * @return bool True if data found, false otherwise
//    */
//    bool Search(const T& NewData)const;
//    /**
//    * @brief Performs in-order traversal
//    *
//    * Traverses the tree in ascending order and applies a user-defined function
//    * to each node.
//    *
//    * @param traverseFunc Pointer to a function taking (const T&, void*)
//    * @param secFunc Pointer to secondary data or accumulator
//    * @return void
//    */
//    void inOrderTraversal(void(*traverseFunc)(const T&, void*), void* secFunc) const;
//    /**
//    * @brief Performs pre-order traversal
//    *
//    * Visits root first, then left and right subtrees recursively.
//    *
//    * @param traverseFunc Pointer to a function taking (const T&, void*)
//    * @param secFunc Pointer to secondary data or accumulator
//    * @return void
//    */
//    void preOrderTraversal(void(*traverseFunc)(const T&, void*), void* secFunc) const;
//    /**
//    * @brief Performs post-order traversal
//    *
//    * Visits all children before processing the parent node.
//    *
//    * @param traverseFunc Pointer to a function taking (const T&, void*)
//    * @param secFunc Pointer to secondary data or accumulator
//    * @return void
//    */
//    void postOrderTraversal(void(*traverseFunc)(const T&, void*), void* secFunc) const;
//
//private:
//    struct Node
//    {
//        /// @brief Stores the data for this node
//        T data;
//        /// @brief Pointer to the left child node
//        Node* LeftLink;
//        /// @brief Pointer to the right child node
//        Node* RightLink;
//        /// @brief Height of this node (used for AVL balancing)
//        int height;
//    };
//
//    /// @brief Root pointer of the binary search tree
//    Node* root;
//    /**
//    * @brief Recursively deletes all nodes in the tree
//    *
//    * Used by the destructor and assignment operator to clear memory.
//    *
//    * @param node Pointer to current node
//    * @return void
//    */
//    void DeleteTree(Node* node);
//    /**
//    * @brief Recursive helper for insertion (AVL version)
//    *
//    * Inserts a new node while maintaining tree balance.
//    *
//    * @param startNode Current node reference
//    * @param NewData Data to insert
//    * @return Node* Pointer to the new or existing node
//    */
//    Node* Insert(Node*& startNode, const T& NewData);
//    /**
//    * @brief Recursive helper for searching the tree
//    *
//    * @param node Current node pointer
//    * @param NewData Value to search for
//    * @return bool True if found, false otherwise
//    */
//    bool Search(Node* node, const T& NewData) const;
//    /**
//    * @brief Recursive helper for in-order traversal
//    *
//    * @param node Current node pointer
//    * @param traverseFunc Function pointer for node processing
//    * @param secFunc Pointer to secondary data
//    * @return void
//    */
//    void inOrderTraversal(Node* node, void(*traverseFunc)(const T&, void*), void* secFunc) const;
//    /**
//    * @brief Recursive helper for pre-order traversal
//    *
//    * @param node Current node pointer
//    * @param traverseFunc Function pointer for node processing
//    * @param secFunc Pointer to secondary data
//    * @return void
//    */
//    void preOrderTraversal(Node* node, void(*traverseFunc)(const T&, void*), void* secFunc) const;
//    /**
//    * @brief Recursive helper for post-order traversal
//    *
//    * @param node Current node pointer
//    * @param traverseFunc Function pointer for node processing
//    * @param secFunc Pointer to secondary data
//    * @return void
//    */
//    void postOrderTraversal(Node* node, void(*traverseFunc)(const T&, void*), void* secFunc) const;
//    /**
//    * @brief Creates a deep copy of another tree recursively
//    *
//    * @param otherNode Pointer to node in the source tree
//    * @return Node* Pointer to new copied node
//    */
//    Node* Copy(const Node* otherNode);
//    /**
//    * @brief Gets the height of a node
//    *
//    * @param node Node pointer
//    * @return int Height of the node, or 0 if null
//    */
//    int getHeight(Node* node);
//    /**
//    * @brief Calculates the balance factor of a node
//    *
//    * @param node Node pointer
//    * @return int Difference between left and right subtree heights
//    */
//    int getBalance(Node* node);
//    /**
//    * @brief Performs a right rotation (AVL balancing)
//    *
//    * @param r Root node of unbalanced subtree
//    * @return Node* New root after rotation
//    */
//    Node* rightRotate(Node* r);
//    /**
//    * @brief Performs a left rotation (AVL balancing)
//    *
//    * @param l Root node of unbalanced subtree
//    * @return Node* New root after rotation
//    */
//    Node* leftRotate(Node* l);
//
//};
////Default Constructor
//template <class T>
//Bst<T>::Bst()
//{
//    root = nullptr;
//}
//// Destructor
//template <class T>
//Bst<T>::~Bst()
//{
//   DeleteTree(root);
//   root = nullptr;
//}
////Copy Constructor
//template <class T>
//Bst<T>::Bst(const Bst& otherBst)
//{
//    root = nullptr;
//    root = Copy(otherBst.root);
//}
////Copy Method
//template <class T>
//typename Bst<T>::Node* Bst<T>::Copy(const Node* otherNode)
//{
//    //Returns a null ptr if Tree to be copied is empty
//    if(otherNode == nullptr)
//    {
//        return nullptr;
//    }
//    //Initialise new node
//    Node* newNode = new Node;
//    //Copying of date from node to new node
//    newNode->data = otherNode -> data;
//    newNode -> LeftLink = Copy(otherNode -> LeftLink);
//    newNode -> RightLink = Copy(otherNode -> RightLink);
//    newNode ->height = otherNode ->height;
//
//    return newNode;
//}
//// Assignment operator overload (Needed as pointer data is used)
//template<class T>
//Bst<T>& Bst<T>::operator = (const Bst& otherBst)
//{
//    if(this != &otherBst)
//    {
//        DeleteTree(root);
//        root = Copy(otherBst.root);
//    }
//    return *this;
//}
////Public Insert method (Takes in an input) Public method for client use
//template <class T>
//void Bst<T>::Insert(const T& NewData)
//{
//    root = Insert(root, NewData);
//}
////Public Search method  (Takes in an input) Public method for client use
//template <class T>
//bool Bst<T>::Search(const T& NewData) const
//{
//    return Search(root, NewData);
//}
////Public Traversal Methods traverseFunc is the function pointer that tells the traversal what do do at each node.
//// *secFunc is a generic pointer to pass in extra information. This is used for collating of data (extraction of data)
//template <class T>
//void Bst<T>::inOrderTraversal(void(*traverseFunc)(const T&, void*), void* secFunc) const
//{
//    inOrderTraversal(root, traverseFunc, secFunc);
//}
////Public Traversal Methods traverseFunc is the function pointer that tells the traversal what do do at each node.
////As of now preOrderTraversal has not been used. It is generally used if there is a need to process children before parent
//template <class T>
//void Bst<T>::preOrderTraversal(void(*traverseFunc)(const T&, void*), void* secFunc) const
//{
//    preOrderTraversal(root, traverseFunc, secFunc);
//}
////Public Traversal Methods traverseFunc is the function pointer that tells the traversal what do do at each node.
////As of now postOrderTraversal has not been used. It is generally used for deletion of tree, hence it has to delete from the children and then the parent
//template <class T>
//void Bst<T>::postOrderTraversal(void(*traverseFunc)(const T&, void*), void* secFunc) const
//{
//    postOrderTraversal(root, traverseFunc, secFunc);
//}
//// Delete Tree private method (Used in conjuncture with destructor)
//// The way it traverses and processes the node is akin to a postOrderTraversal
//template <class T>
//void Bst<T>::DeleteTree(Node* node)
//{
//    if (node == nullptr)
//    {
//        return;
//    }
//    DeleteTree(node ->LeftLink);
//    DeleteTree(node -> RightLink);
//    delete node;
//}
////Private insert method (Recursion)
//template <class T>
//typename Bst<T>::Node* Bst<T>::Insert(Node*& startNode, const T& NewData)
//{
//    // This is a generic insertion. It checks if the startNode or root is a nullptr, if it is it will create a new node.
//    if (startNode == nullptr)
//    {
//        Node * newNode =  new Node;
//
//        newNode->data = NewData;
//        newNode->LeftLink = nullptr;
//        newNode->RightLink = nullptr;
//        newNode->height = 1;
//        return newNode;
//    }
//    //If a root exists, it will first check if the data is the same with the one in the node.
//    //If it is return the node. This would mean insertion wont be done as same data is found.
//    else
//    {
//    if(startNode->data == NewData)
//    {
//        return startNode;
//    }
//    // The follow 2 else blocks compares data that was inserted with the node, if it is lesser it will go left
//    // If it is larger, it will traverse right. This is done with recursion, so the startnode will always be passed
//    // back to the function essentially pointing to a new "root" while going downwards the tree.
//    else if (startNode ->data > NewData)
//    {
//        startNode->LeftLink = Insert(startNode ->LeftLink, NewData);
//    }
//    else
//    {
//        startNode->RightLink = Insert(startNode ->RightLink, NewData);
//    }
//    return startNode;
//    }
//    // Using private function getHeight, it will store the height of nodes with children in the variables.
//    int leftHeight = getHeight(startNode->LeftLink);
//    int rightHeight = getHeight(startNode->RightLink);
//    // If left height is bigger than right height, it will use itself (1) + the left subtree.
//    // This would calculate the height of the tree. The else block does the reverse (1 + height of right subtree)
//    // if the conditions were flipped
//    if(leftHeight > rightHeight)
//    {
//        startNode->height = 1 + leftHeight;
//    }
//    else
//    {
//        startNode->height = 1 + rightHeight;
//    }
//    // This line checks if the node is balanced 0 - balanced, diff of |1| still balanced
//    // Difference of more than 1, unbalanced.
//    int balance = getBalance(startNode);
//    // The subsequent if statemetns checks if balance is more than 1 and left side is too long,
//    // Right rotation to be done,
//    if(balance > 1 && NewData < startNode->LeftLink->data)
//    {
//        return rightRotate(startNode);
//    }
//    // If balance is lesser than -1 meaning difference more than 1, and right side is too long,
//    // left rotation to be done.
//    if(balance < -1 && NewData > startNode->RightLink->data)
//    {
//        return leftRotate(startNode);
//    }
//    // If balance is more than 1, and there is a node in the right subtree of the left child,
//    // Fir perform a left rotation of the left child, and then a right rotation
//    if(balance > 1 && NewData > startNode->LeftLink->data)
//    {
//        startNode->LeftLink = leftRotate(startNode->LeftLink);
//        return rightRotate(startNode);
//    }
//    // If balance is more than 1, and there is a node in the left subtree of the right child
//    // Afterwards rotate left on the original node, making the original node the parent
//    if(balance < -1 && NewData < startNode->RightLink->data)
//    {
//        startNode->RightLink = rightRotate(startNode->RightLink);
//        return leftRotate(startNode);
//    }
//    return startNode;
//}
////Private Search method (Recursion)
//template <class T>
//bool Bst<T>::Search(Node * node, const T& NewData) const
//{
//    if(node == nullptr)
//    {
//        return false;
//    }
//    if(node -> data == NewData)
//    {
//        return true;
//    }
//    if(NewData < node->data)
//    {
//        return Search(node->LeftLink, NewData);
//    }
//    else
//    {
//        return Search(node->RightLink, NewData);
//    }
//}
////Traversal private methods (Recursion)
////Nodes are passed as parameters, traverseFunc(What to be done per node) secFunc to pass in extra information.
////Nodes can be passed here as it is hidden behind a private method. Only this class can call this function.
////All other instances of traversals has to be done through the public method which does not expose the Node.
//template <class T>
//void Bst<T>::inOrderTraversal(Node* node, void(*traverseFunc)(const T&, void*), void* secFunc) const
//{
//    if (node != nullptr)
//    {
//        inOrderTraversal(node->LeftLink, traverseFunc, secFunc);
//        traverseFunc(node -> data, secFunc);
//        inOrderTraversal(node->RightLink, traverseFunc, secFunc);
//    }
//}
//
//template <class T>
//void Bst<T>::preOrderTraversal(Node* node, void(*traverseFunc)(const T&, void*), void* secFunc) const
//{
//    if(node != nullptr)
//    {
//        traverseFunc(node -> data, secFunc);
//        preOrderTraversal(node->LeftLink, traverseFunc, secFunc);
//        preOrderTraversal(node->RightLink, traverseFunc, secFunc);
//    }
//}
//
//template <class T>
//void Bst<T>::postOrderTraversal(Node* node, void(*traverseFunc)(const T&, void*), void* secFunc) const
//{
//    if(node != nullptr)
//    {
//        postOrderTraversal(node -> LeftLink, traverseFunc, secFunc);
//        postOrderTraversal(node -> RightLink, traverseFunc, secFunc);
//        traverseFunc(node -> data, secFunc);
//    }
//}
//// Returns height of the node
//template<class T>
//int Bst<T>::getHeight(Node* node)
//{
//    if(node == nullptr)
//    {
//        return 0;
//    }
//    return node->height;
//}
//// Checks balance of the tree
//template<class T>
//int Bst<T>::getBalance(Node* node)
//{
//    if(node == nullptr)
//    {
//        return 0;
//    }
//    return getHeight(node->LeftLink) - getHeight(node->RightLink);
//}
////
//template<class T>
//typename Bst<T>::Node* Bst<T>::rightRotate(Node* r)
//{
//    // r is the root of the unbalanced tree
//    // l is the left child of r
//    // temp is the right child of l;
//    Node* l = r->LeftLink;
//    Node* temp = l->RightLink;
//
//    //Make l's right subtree equal to r
//    l->RightLink = r;
//    // move l subtree(temp) to the left subtree of r
//    r->LeftLink = temp;
//
//    int leftHeight;
//    int rightHeight;
//
//    //After rotation left and right height must be calculated
//    leftHeight = getHeight(r->LeftLink);
//    rightHeight = getHeight(r->RightLink);
//    // as r is now the child, its height is update first
//    if(leftHeight > rightHeight)
//    {
//        r->height = 1 + leftHeight;
//    }
//    else
//    {
//        r->height = 1 + rightHeight;
//    }
//    // Updates l's height
//    leftHeight = getHeight(l->LeftLink);
//    rightHeight = getHeight(l->RightLink);
//    if(leftHeight > rightHeight)
//    {
//        l->height = 1 + leftHeight;
//    }
//    else
//    {
//        l->height = 1 + rightHeight;
//    }
//    // return the new root.
//    return l;
//}
//
//template<class T>
//typename Bst<T>::Node* Bst<T>::leftRotate(Node* l)
//{
//    // l is the root of the unbalanced subtree
//    // r is the left
//    Node* r = l->RightLink;
//    // temp is the right child of r
//    Node* temp = r->LeftLink;
//    // Make r subtree equal to l
//    r->LeftLink = l;
//    // Move r subtree to the right subtree of l
//    l->RightLink = temp;
//
//    int leftHeight;
//    int rightHeight;
//    // Updates height
//    leftHeight = getHeight(l->LeftLink);
//    rightHeight = getHeight(l->RightLink);
//    // as l is the new child its height is updated first
//    if(rightHeight > leftHeight)
//    {
//        l->height = 1 + rightHeight;
//    }
//    else
//    {
//        l->height = 1 + leftHeight;
//    }
//    // Updates r(new parent) height
//    rightHeight = getHeight(r->LeftLink);
//    leftHeight = getHeight(r->RightLink);
//    if(rightHeight > leftHeight)
//    {
//        r->height = 1 + rightHeight;
//    }
//    else
//    {
//        r->height = 1 + leftHeight;
//    }
//    // returns new parent
//    return r;
//}
#endif // BST_H_INCLUDED
