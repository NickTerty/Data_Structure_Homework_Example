#include<iostream>
#include<utility>
#include<algorithm>
#include<string>
using namespace std;

namespace std {
    template <class K, class E>
    ostream& operator<<(ostream& os, const pair<K, E>& p) {
        os << "[" << p.first << ", " << p.second << "] ";
        return os;
    }
}

template<class T> class Tree;
template<class K, class E> class BinarySearchTree;

template<class T>
void ChangeSize1D(T*& array, int initialSize, int targetSize){
    T* temp = new T[targetSize];
    for(int i = 0; i < initialSize; i++){
        temp[i] = array[i];
    }
    delete[] array;
    array = temp;
}

// === Stack ===

template<class T>
class Stack{
private:
    T *stack;
    int top;
    int capacity;
public:
    Stack(int stackCapacity = 10);
    ~Stack() { delete[] stack; }
    bool isEmpty() const;
    T &Top() const;
    void push(const T &item);
    void pop();
};

template<class T>
Stack<T>::Stack(int stackCapacity): capacity(stackCapacity){
    if(this->capacity < 1){
        throw "Stack capacity must be >0";
    }
    stack = new T[capacity];
    this->top = -1;
}

template<class T>
inline bool Stack<T>::isEmpty() const{
    return (this->top == -1);
}

template<class T>
inline T& Stack<T>::Top() const{
    if(isEmpty()){
        throw "Stack is empty";
    }
    return this->stack[top];
}

template<class T>
void Stack<T>::push(const T& x){
    if(this->top == this->capacity - 1){
        ChangeSize1D(stack, capacity, 2 * capacity);
        capacity *= 2;
    }
    stack[++top] = x;
}

template<class T>
void Stack<T>::pop(){
    if(isEmpty()){
        throw "Stack is empty";
    }
    top--;
}

// === Queue ===

template<class T>
class Queue {
private:
    T *array;
    int capacity;
    int front, rear;
public:
    Queue(int queueCapacity = 10);
    ~Queue();
    bool isEmpty() const;
    T &Front() const;
    T &Rear() const;
    void Push(const T& x);
    void Pop();
};

template<class T>
Queue<T>::Queue(int queueCapacity) : capacity(queueCapacity) {
    if(capacity < 1) {
        throw "Capacity must be >= 0";
    }
    array = new T[capacity];
    front = rear = 0;
}

template<class T>
Queue<T>::~Queue() {
    delete[] array;
}

template<class T>
inline bool Queue<T>::isEmpty() const {
    return front == rear;
}

template<class T>
inline T& Queue<T>::Front() const {
    if(isEmpty()){
        throw "Queue is empty. No front element.";
    }
    return array[(front + 1) % capacity];
}

template<class T>
inline T& Queue<T>::Rear() const {
    if(isEmpty()){
        throw "Queue is empty. No rear element.";
    }
    return array[rear];
}

template<class T>
void Queue<T>::Push(const T& x) {
    if((rear + 1) % capacity == front) {
        T *newQueue = new T[2 * capacity];
        int start = (front + 1) % capacity;
        
        if(start < 2) {
            copy(array + start, array + start + capacity - 1, newQueue);
        }
        else {
            copy(array + start, array + capacity, newQueue);
            copy(array, array + rear + 1, newQueue + capacity - start);
        }
        
        front = 2 * capacity - 1;
        rear = capacity - 2;
        capacity *= 2;
        delete[] array;
        array = newQueue;
    }
    
    rear = (rear + 1) % capacity;
    array[rear] = x;
}

template<class T>
void Queue<T>::Pop() {
    if(isEmpty()) {
        throw "Queue is empty. No element to pop.";
    }
    front = (front + 1) % capacity;
}

// === Tree and TreeNode

template<class T>
class TreeNode{
    friend class Tree<T>;
    template<class K, class E> friend class BinarySearchTree; 

private:
    T data;
    TreeNode<T> *leftChild;
    TreeNode<T> *rightChild;
    int leftSize;

public:
    TreeNode() : leftChild(0), rightChild(0), leftSize(0) {}
    TreeNode(const T& d) : data(d), leftChild(0), rightChild(0), leftSize(0) {}
    TreeNode(const T& d, TreeNode<T>* l, TreeNode<T>* r) : data(d), leftChild(l), rightChild(r), leftSize(0) {}
    ~TreeNode() {}
};

template<class T>
class Tree{
protected: 
    TreeNode<T> *root;
    
public: 
    Tree() : root(0) {}
    void Visit(TreeNode<T> *currentNode);
    void inOrder(); 
    void inOrder(TreeNode<T> *currentNode); 
    void preOrder();
    void preOrder(TreeNode<T> *currentNode);
    void postOrder();
    void postOrder(TreeNode<T> *currentNode);
    void nonRecInOrder();
    void levelOrder();
};

template<class T>
void Tree<T>::Visit(TreeNode<T> *currentNode){
    cout << currentNode->data << " "; 
}

template<class T>
void Tree<T>::inOrder(){
    inOrder(this->root);
}

template<class T>
void Tree<T>::inOrder(TreeNode<T> *currentNode){
    if(currentNode){
        inOrder(currentNode->leftChild);
        Visit(currentNode);
        inOrder(currentNode->rightChild);
    }
}

template<class T>
void Tree<T>::preOrder(){
    preOrder(this->root);
}

template<class T>
void Tree<T>::preOrder(TreeNode<T> *currentNode){
    if(currentNode){
        Visit(currentNode);
        preOrder(currentNode->leftChild);
        preOrder(currentNode->rightChild);
    }
}

template<class T>
void Tree<T>::postOrder(){
    postOrder(this->root);
}

template<class T>
void Tree<T>::postOrder(TreeNode<T> *currentNode){
    if(currentNode){
        postOrder(currentNode->leftChild);
        postOrder(currentNode->rightChild);
        Visit(currentNode);
    }
}

template<class T>
void Tree<T>::nonRecInOrder(){
    Stack<TreeNode<T>*> s;
    TreeNode<T> *currentNode = root;
    while (true){
        while(currentNode){
            s.push(currentNode);
            currentNode = currentNode->leftChild;
        }
        if(s.isEmpty()){
            return;
        }
        currentNode = s.Top();
        s.pop();
        Visit(currentNode);
        currentNode = currentNode->rightChild;
    }
}

template<class T>
void Tree<T>::levelOrder(){
    Queue<TreeNode<T> *> q;
    TreeNode<T> *currentNode = root;
    while(currentNode){
        Visit(currentNode);
        if(currentNode->leftChild){
            q.Push(currentNode->leftChild);
        }
        if(currentNode->rightChild){
            q.Push(currentNode->rightChild);
        }
        if(q.isEmpty()){
            return;
        }
        currentNode = q.Front();
        q.Pop();
    }
}

// Binary Search Tree

template <class K, class E>
class BinarySearchTree: public Tree<pair<K,E>>{
private:
    void printHelper(TreeNode<pair<K,E>>* node, string indent, bool isRight);
public:
    pair<K, E> *Get(const K &k);
    pair<K, E> *Get(TreeNode<pair<K, E>> *p, const K &k);
    pair<K, E> *RankGet(int r);
    void Insert(const pair<K, E> &thePair);
    void Split(const K &k, BinarySearchTree<K, E> &small, pair<K, E> *&mid, BinarySearchTree<K, E> &big);
    void printTree();
};

template <class K, class E>
pair<K,E>* BinarySearchTree<K, E>::Get(const K &k){
    TreeNode<pair<K, E>> *currentNode = this->root;
    while(currentNode){
        if(k < currentNode->data.first){
            currentNode = currentNode->leftChild;
        }
        else if(k > currentNode->data.first){
            currentNode = currentNode->rightChild;
        }
        else{
            return &currentNode->data;
        }
    }
    return 0; // if not found
}

template <class K, class E>
pair<K,E>* BinarySearchTree<K, E>::Get(TreeNode<pair<K, E>> *p, const K &k){
    if(!p){
        return 0;
    }
    if(k < p->data.first){
        return Get(p->leftChild, k);
    }
    if(k > p->data.first){
        return Get(p->rightChild, k);
    }
    return &p->data;
}

template <class K, class E>
pair<K,E>* BinarySearchTree<K, E>::RankGet(int r){
    TreeNode<pair<K, E>> *currentNode = this->root;
    while(currentNode){
        if(r < currentNode->leftSize){
            currentNode = currentNode->leftChild;
        }
        else if(r > currentNode->leftSize){
            r -= currentNode->leftSize;
            currentNode = currentNode->rightChild;
        }
        else{
            return &currentNode->data;
        }
    }
    return 0;
}

template<class K, class E>
void BinarySearchTree<K, E>::Insert(const pair<K, E> &thePair){
    TreeNode<pair<K, E>> *p = this->root, *pp = 0;
    while(p){
        pp = p;
        if(thePair.first < p->data.first){
            p = p->leftChild;
        }
        else if(thePair.first > p->data.first){
            p = p->rightChild;
        }
        else{
            p->data.second = thePair.second;
            return;
        }
    }
    
    p = new TreeNode<pair<K, E>>(thePair);
    if(this->root){
        if(thePair.first < pp->data.first){
            pp->leftChild = p;
        }
        else{
            pp->rightChild = p;
        }
    }
    else{
        this->root = p;
    }
}

template<class K, class E>
void BinarySearchTree<K,E>::Split(const K &k, BinarySearchTree<K, E> &small, pair<K, E> *&mid, BinarySearchTree<K, E> &big){
    if(!this->root){
        small.root = big.root = 0;
        return; // empty tree
    }
    // s: small, b: big
    TreeNode<pair<K, E>> *sHead = new TreeNode<pair<K, E>>;
    TreeNode<pair<K, E>> *s = sHead;
    TreeNode<pair<K, E>> *bHead = new TreeNode<pair<K, E>>;
    TreeNode<pair<K, E>> *b = bHead;
    TreeNode<pair<K, E>> *currentNode = this->root;

    while(currentNode){
        if(k < currentNode->data.first){
            b->leftChild = currentNode;
            b = currentNode;
            currentNode = currentNode->leftChild;
        }
        else if(k > currentNode->data.first){
            s->rightChild = currentNode;
            s = currentNode;
            currentNode = currentNode->rightChild;
        }
        else{
            s->rightChild = currentNode->leftChild;
            s->leftChild = currentNode->rightChild;
            small.root = sHead->rightChild;
            delete sHead;
            big.root = bHead->leftChild;
            delete bHead;
            mid = new pair<K, E>(currentNode->data.first, currentNode->data.second);
            delete currentNode;
            return;
        }
    }
    s->rightChild = b->leftChild = 0;
    small.root = sHead->rightChild;
    delete sHead;
    big.root = bHead->leftChild;
    delete bHead;
    mid = 0;
    return;
}

template<class K, class E>
void BinarySearchTree<K,E>::printHelper(TreeNode<pair<K,E>>* node, string indent, bool isRight){
    if(!node) return;
    printHelper(node->rightChild, indent + (isRight ? "     " : "|    "), true);
    cout << indent << (isRight ? "R----" : "L----");
    cout << "[" << node->data.first << ", " << node->data.second << "]\n";
    printHelper(node->leftChild, indent + (isRight ? "|    " : "     "), false);
}
 
template<class K, class E>
void BinarySearchTree<K,E>::printTree(){
    if(!this->root){
        cout << "(空樹)\n";
        return;
    }
    printHelper(this->root->rightChild, "     ", true);
    cout << "[" << this->root->data.first << ", " << this->root->data.second << "]\n";
    printHelper(this->root->leftChild, "     ", false);
}

int main() {
    BinarySearchTree<int, string> bst;

    cout << "開始輸入資料進入 Binary Search Tree..." << endl;
    cout << "請輸入 key (整數) 和 value (字串)，輸入 key = -1 結束輸入。" << endl;
    cout << "若輸入 key 不是整數或者是超出 int 的範圍(-2,147,483,648 ~ 2,147,483,647)，會直接強制停止輸入。" << endl;

    int key;
    string value;
    while (true) {
        cout << "Key: ";
        cin >> key;

        if (!cin) {
            cout << "輸入結束。" << endl;
            break;
        }
        if (key == -1) {
            cout << "偵測到結束指令 (-1)，停止輸入。" << endl;
            break;
        }

        cout << "Value: ";
        cin.ignore();
        getline(cin, value);

        bst.Insert(pair<int, string>(key, value));
    }

    cout << "\n===================================" << endl;
    
    cout << "=== 前序走訪 (Pre-Order) ===" << endl;
    bst.preOrder();
    cout << "\n\n";

    cout << "=== 中序走訪 (In-Order) ===" << endl;
    bst.inOrder();
    cout << "\n\n";

    cout << "=== 後序走訪 (Post-Order) ===" << endl;
    bst.postOrder();
    cout << "\n\n";

    // 與中序走訪結果一致
    // cout << "=== 非遞迴中序走訪 (Non-Recursive In-Order) ===" << endl;
    // bst.nonRecInOrder();
    // cout << "\n\n";

    cout << "=== 階層走訪 (Level-Order) ===" << endl;
    bst.levelOrder();
    cout << "\n";
    
    cout << "===================================" << endl;

    cout << "\n=== 樹狀結構 ===" << endl;
    bst.printTree();

    cout << "\n=== Binary Search ===" << endl;
    cout << "請輸入要搜尋的 key (輸入 -1 結束)。" << endl;
    cout << "若輸入 key 不是整數或者是超出 int 的範圍(-2,147,483,648 ~ 2,147,483,647)，會直接強制停止輸入。" << endl;

    int searchKey;
    while (true) {
        cout << "搜尋 Key: ";
        cin >> searchKey;

        if (!cin || searchKey == -1) {
            cout << "結束搜尋。" << endl;
            break;
        }

        pair<int, string> *result = bst.Get(searchKey);
        if (result) {
            cout << "找到了: " << *result << endl;
        } else {
            cout << "找不到 key = " << searchKey << " 的資料。" << endl;
        }
    }

    return 0;
}