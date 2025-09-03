
#ifndef position_h
#define position_h

#include "rbnode.h"

template <typename T> class RBTree;
template <typename T> class Iterator;

template <typename T>
class Position {

  friend class RBTree<T>;
  friend class Iterator<T>;

  public:
    Position();
    const T &operator*() const; // throws IllegalState and NoSuchObject

  private:
    RBNode<T> *node;
    RBNode<T> *s;   // pointer to RBTree<T>::sentinel

}; // Position<T> class


template <typename T> // default constructor
Position<T>::Position()
{
        
    node = nullptr;
    s = nullptr;
        
}

 
template <typename T> // overloaded * operator
const T& Position<T>::operator*() const
{
    
    if (node == nullptr)
    {
        throw IllegalState("ERROR: node object in Position class is pointing to NULL");
    }
    
    else if (node->parent == nullptr)
    {
        throw NoSuchObject("ERROR: node object in Position class is pointing to the super root");
    }
    
    else
    {
        return node->object; // returns the object of whatever the position node is pointing to (an object in RBTree)
    }
    
}



#endif /* position_h */
