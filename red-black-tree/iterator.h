
#ifndef iterator_h
#define iterator_h

#include "rbnode.h"

template <typename> class Position;
template <typename> class RBTree;


template <typename T>
class Iterator {

  friend class Position<T>;
  friend class RBTree<T>;

  public:
    Iterator();
    Iterator( const Position<T> & );
    const T &operator*(); // throws IllegalState and NoSuchObject
    Iterator<T> &operator++( int ); // throws IllegalState and NoSuchObject
    bool operator==( const Iterator & ) const; // throws IllegalState
    bool operator!=( const Iterator & ) const; // throws IllegalState

  private:
    RBNode<T> *v; // current node
    RBNode<T> *s; // pointer to RBTree<T>::sentinel

}; // Iterator<T> class


template <typename T> // default constructor
Iterator<T>::Iterator()
{
    
    v = nullptr;
    s = nullptr;
    
}



template <typename T> // copy constructor
Iterator<T>::Iterator(const Position<T> & positionObj)
{
    
    v = positionObj.node;
    s = nullptr;
    
}


 
template <typename T> // overloaded * operator
const T & Iterator<T>::operator*()
{
    
    if (v == nullptr)
    {
        throw IllegalState("ERROR: node object in Iterator class is pointing to NULL");
    }
    
    else if (v->parent == nullptr)
    {
        throw NoSuchObject("ERROR: node object in Iterator class is pointing to the super root");
    }
    
    else
    {
        return v->object; // returns the object of whatever the position node is pointing to (an object of type RBNode)
    }
    
}



template <typename T> // overloaded ++ operator
Iterator<T> & Iterator<T>::operator++(int integer)
{

    if (v == nullptr)
    {
        throw IllegalState("ERROR: node object in Iterator class is pointing to NULL");
    }
    
    else if (v->parent == nullptr)
    {
        throw NoSuchObject("ERROR: node object in Iterator class is pointing to the super root");
    }
    
    else
    {
        RBNode<T> *w = v->right;
        
        if (w->left != nullptr && w->right != nullptr)
        {
            while (w->left != nullptr && w->right != nullptr)
            {
                v = w;
                w = w->left;
                
            } // end while
             
        } // end if
        
        else
        {
            w = v->parent;
            
            while (v == w->right)
            {
                v = w;
                w = w->parent;
                
            } // end while
            
            v = w;
            
        } // end else
        
        return *this;

    }
    
}



template <typename T> // overloaded equality operator
bool Iterator<T>::operator==(const Iterator & iteratorObj) const
{
    
    if (v == nullptr)
    {
        throw IllegalState("ERROR: node object in == operator is pointing to null\n");
    }
    
    if (this->v == iteratorObj.v)
    {
        return true;
    }
    
    else
    {
        return false;
    }
    
}



template <typename T>  // overloaded inequality operator
bool Iterator<T>::operator!=(const Iterator & iteratorObj) const
{
    
    if (v == nullptr)
    {
        throw IllegalState("ERROR: node object in != operator is pointing to null\n");
    }
    
    if (this->v != iteratorObj.v)
    {
        return true;
    }
    
    else
    {
        return false;
    }
    
}



#endif /* iterator_h */
