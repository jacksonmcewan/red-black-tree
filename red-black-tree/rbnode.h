
#ifndef rbnode_h
#define rbnode_h

enum Color {RED, BLACK};

template<class T>
class RBNode {

  public:
    RBNode(const T & = T(), RBNode<T> *sentinel = nullptr);

    T object;
    RBNode<T> *parent;
    RBNode<T> *left;
    RBNode<T> *right;
    
    Color color; // e.g., color = BLACK (note the capitalization of the class vs the object)

    bool isRed() const { return color == RED; };
    bool isBlack() const { return color == BLACK; };
    void setRed() { color = RED; };
    void setBlack() { color = BLACK; };
    
}; // RBNode class


template <typename T>
RBNode<T>::RBNode(const T& newObj, RBNode<T> *sentinel)
{
    
    parent = nullptr,
    left = sentinel,
    right = sentinel,
    color = BLACK;
    
    this->object = newObj;
    
}

#endif /* rbnode_h */
