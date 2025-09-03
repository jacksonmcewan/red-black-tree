
#ifndef rbtree_h
#define rbtree_h

#include "rbnode.h"
#include "errors.h"
#include "iterator.h"

#include <list>

template <typename T> class BSTree; 

template <typename T>
class RBTree {

  public:
    RBTree();
    RBTree( const RBTree<T> & );
    ~RBTree();
    Iterator<T> begin() const;
    void clear();
    bool empty() const;
    Iterator<T> end() const;
    Position<T> find( const T & ) const; // throws NoSuchObject
    int height() const;
    void insert( const T & ); // throws DuplicateObject
    T remove( const T & ); // throws NoSuchObject
    const RBTree<T> &operator=( const RBTree<T> & );
    
    list< Position<T> > preorderToList() const;

  private:
    RBNode<T> *root;     // points to the super root
    RBNode<T> *sentinel; // points to the black sentinel/external node
    
    RBNode<T> * insert( RBNode<T> * , const T &  );
    void remedyDoubleRed(RBNode<T> * );
    RBNode<T> *restructure(RBNode<T> * );
    void rotateLeft(RBNode<T>* );
    void rotateRight(RBNode<T>* );

    void removeNodeWithFewerThanTwoChildren( RBNode<T> * );
    void removeNodeWithTwoChildren( RBNode<T> * );
    void recolorOrRemedy(RBNode<T>* , RBNode<T>* , Color );
    void remedyDoubleBlack(RBNode<T> * , RBNode<T> * );
    RBNode<T> *getMinNode( RBNode<T> * toGet) const; // private function to return the smallest node
    
    int height( RBNode<T> *node ) const;
    void clear( RBNode<T> * ); // use a post-order traversal
    RBNode<T> *copy( RBNode<T> * ); // use a post-order traversal
    RBNode<T> *find( RBNode<T> *, const T & ) const;

    list< Position<T> > preorderToList( RBNode<T> * ) const;

    // Fill in the private methods based on lecture.  We can discuss
    // these further.
    
}; // RBTree<T> class




// CONSTRUCTORS, DESRUCTOR

template <typename T>  // default constructor
RBTree<T>::RBTree()
{
    
    root = new RBNode<T>;
    
    sentinel = new RBNode<T>;
    
    root->left = sentinel;
    
}


template <typename T> // copy constructor
RBTree<T>::RBTree(const RBTree<T> & tree)
{
    
    sentinel = new RBNode<T>;
    
    root = new RBNode<T>();
    *this = tree;
    
}


template <typename T> // destructor
RBTree<T>::~RBTree()
{

    clear();
    delete root;
    delete sentinel;

    
}





// CLEAR FUNCTIONS

template <typename T> // public clear function
void RBTree<T>::clear()
{
        
    if (!empty())
    {
        clear(root->left);
    }
    
    root->left = sentinel;
    
}


template <typename T> // private clear function, called by overloaded = operator
void RBTree<T>::clear( RBNode<T> *node )
{

    if (node != sentinel && node != nullptr)
    {
            
        clear(node->left);
        clear(node->right);

        delete node;

    }
        
}





// EMPTY FUNCTION

template <typename T>
bool RBTree<T>::empty() const // public empty function (is the tree empty?)
{

    if (root->left == sentinel)
    {
        return true;
    }
    
    return false;

}





// BEGIN & END FUNCTIONS

template <typename T> // public begin function to reach a tree's smallest node
Iterator<T> RBTree<T>::begin() const
{
    
    if (empty())
    {
        throw NoSuchObject("ERROR: no object found in begin()\n");
    }
    
    Iterator<T> smallest;
    smallest.v = getMinNode(root->left);
    smallest.s = sentinel;
    
    return smallest;
    
}


template <typename T> // public end function to reach a tree's super root
Iterator<T> RBTree<T>::end() const
{

    Iterator<T> last;
    last.v = root; // creates an iterator object and initializes to the super root
    last.s = sentinel;

    return last;
    
}





// FIND FUNCTIONS

template <typename T> // public find function
Position<T> RBTree<T>::find( const T & toFind) const
{
        
    if (empty())
    {
        throw NoSuchObject("ERROR: tree is empty");
    }
    
    Position<T> position; // creates position object to return from private fund function
        
    position.node = find(root->left, toFind);
                
    return position;
    
}


template <typename T> // private find function (recursive)
RBNode<T> * RBTree<T>::find( RBNode<T> *node, const T & obj) const
{
          
    if (node == sentinel)
    {
        throw NoSuchObject("ERROR: object not found");
    }
                
    if (obj == node->object)
    {
        return node;
    }
    
    else if (obj > node->object) // object called is larger than the node's object
    {
        return find(node->right, obj);
    }
    
    else if (obj < node->object) // object called is smaller than the node's object
    {
        return find(node->left, obj);
    }
    
    else
    {
        throw NoSuchObject("ERROR: object not found");
    }
    
}





// HEIGHT FUNCTIONS

template <typename T> // public height function
int RBTree<T>::height() const
{
    
    if (empty())
    {
        return 0;
    }
    
    return height(root->left);

}


template <typename T> // private height function
int RBTree<T>::height( RBNode<T> *getHeight ) const
{
    
    int leftH = 1;
    int rightH = 1;
            
    if (getHeight->left != sentinel)
    {
        leftH = height(getHeight->left);
        leftH++;
    }
    
    if (getHeight->right != sentinel)
    {
        rightH = height(getHeight->right);
        rightH++;
    }
    
    if (leftH > rightH)
    {
        return leftH++;
    }
    
    else
    {
        return rightH++;
    }
    
}





// INSERT FUNCTIONS

template <typename T> // public insert function
void RBTree<T>::insert(const T & object)
{
    
    RBNode<T> *node = nullptr;
    
    if (empty()) // inserting to an empty tree
    {
                
        node = new RBNode<T>;

        node->parent = root;
        root->left = node;

        node->object = object;

        node->left = sentinel;
        node->right = sentinel;
        
        node->setBlack();
        
    }
    
    else // tree is not empty, calls private insert
    {
                
        node = insert(root->left, object); // this should insert a black object
        remedyDoubleRed(node);
        
    }
    
    if (root->left->color == RED)
    {
        root->left->setBlack();
    }

}
    

template <typename T> // private insert
RBNode<T> * RBTree<T>::insert(RBNode<T> *node, const T & toInsert)
{
    
    if (toInsert > node->object) // if the inserted object is greater than the object stored at the node
    {
        
        if (node->right == sentinel) // there is no right child
        {
                        
            RBNode<T> *newNode;
            newNode = new RBNode<T>;

            newNode->object = toInsert;
            newNode->setRed();

            newNode->parent = node;
            node->right = newNode;
            
            newNode->right = sentinel;
            newNode->left = sentinel;
            
            return newNode;

        }
        
        else if (toInsert == node->right->object)
        {
            throw DuplicateObject("ERROR: duplicate object!");
        }

        else // recursion
        {
            return insert(node->right, toInsert);
        }

    }

    else // toInsert is smaller than than the object stored at the the specific node
    {

        if (node->left == sentinel) // there is no left child
        {

            RBNode<T> *newNode;
            newNode = new RBNode<T>;

            newNode->object = toInsert;
            newNode->setRed();

            node->left = newNode;
            newNode->parent = node;
            
            newNode->right = sentinel;
            newNode->left = sentinel;
            
            return newNode;
            
        }
        
        else if (toInsert == node->left->object)
        {
            throw DuplicateObject("ERROR: duplicate object!");
        }

        else // recursion
        {
            return insert(node->left, toInsert);
        }

    }
            
}


template <typename T> // function to remedy two red nodes
void RBTree<T>::remedyDoubleRed(RBNode<T> *z)
{
    
    RBNode<T> *v = z->parent;
    RBNode<T> *u = v->parent; // the grandparent of z
    RBNode<T> *w = nullptr;
        
    if (v == u->right) // z is the left child
    {
        w = u->left;
    }
    
    else // z is the right child
    {
        w = u->right;
    }
    
    if (v == root->left || v->color == BLACK)
    {
        return;
    }
    
    if (w->color == BLACK) // case 1
    {
        
        v = restructure(z);
        v->setBlack();
        v->left->setRed();
        v->right->setRed();
    }
    
    else // case 2
    {

        v->setBlack();
        w->setBlack();
        
        if (u == root->left)
        {
            return;
        }
        
        u->setRed();
        remedyDoubleRed(u);
        
    }
    
}


template <typename T>
RBNode<T>* RBTree<T>::restructure(RBNode<T> * x)
{
    
    RBNode<T> *y = x->parent;
    RBNode<T> *z = y->parent;
    
    if (y == z->left)
    {
        
        if (x == y->right) // case 1
        {
            
            rotateLeft(y);
            rotateRight(z);
            return x;
            
        }
        
        else // case 2
        {
            
            rotateRight(z);
            return y;
            
        }
        
    }
    
    else
    {
        
        if (x == y->right) // case 3
        {
            
            rotateLeft(z);
            return y;
            
        }
        
        else // case 4
        {
            
            rotateRight(y);
            rotateLeft(z);
            return x;
            
        }
        
    }
    
}


template <typename T>
void RBTree<T>::rotateLeft(RBNode<T> *x)
{
    
    RBNode<T> *y = x->right;
    x->right = y->left;
    
    if (y->left != sentinel)
    {
        y->left->parent = x;
    }
    
    y->parent = x->parent;
    
    if (x->parent == root)
    {
        root->left = y;
    }
    
    else if (x == x->parent->left) // left child
    {
        x->parent->left = y;
    }
    
    else // right child
    {
        x->parent->right = y;
    }
    
    y->left = x;
    x->parent = y;
    
}


template <typename T>
void RBTree<T>::rotateRight(RBNode<T> *x)
{
    
    RBNode<T> *y = x->left;
    x->left = y->right;
    
    if (y->right != sentinel)
    {
        y->right->parent = x;
    }
    
    y->parent = x->parent;
    
    if (x->parent == root)
    {
        root->left = y;
    }
    
    else if (x == x->parent->left) // left child
    {
        x->parent->left = y;
    }
    
    else // right child
    {
        x->parent->right = y;
    }
    
    y->right = x;
    x->parent = y;
    
}





// COPY FUNCTIONS

template <typename T> // public copy function, overloaded = operator
const RBTree<T> &RBTree<T>::operator=( const RBTree<T> &toCopy)
{

    if (toCopy.empty())
    {
        throw NoSuchObject("ERROR: Tree is empty, cannot copy\n");
    }
    
    if (&toCopy != this)
    {
        
        clear(); // clears the global tree, prepared to be copied onto from toCopy
                
        root->left = copy(toCopy.root->left);
        root->left->parent = root;
        
    }
    
    return *this;
    
}


template <typename T> // private copy function (recursive)
RBNode<T> *RBTree<T>::copy( RBNode<T> *node )
{

    if (node->left == nullptr || node->right == nullptr)
    {
        return sentinel;
    }
    
    else
    {
        
        RBNode<T> *rb = new RBNode<T>;
        rb->left = sentinel;
        rb->right = sentinel;
        
        rb->color = node->color;
        rb->object = node->object;

        rb->left = copy(node->left);
        rb->left->parent = rb;
        
        rb->right = copy(node->right);
        rb->right->parent = rb;
                    
        return rb;
        
    }
    
}





// REMOVE FUNCTIONS

template <typename T> // public remove
T RBTree<T>::remove(const T &object)
{
    
    if (empty())
    {
        throw NoSuchObject("ERROR: cannot remove, tree is empty\n");
    }
    
    RBNode<T> *removalNode = find(root->left, object);
    
    if (removalNode == root->left && removalNode->left == sentinel && removalNode->right == sentinel)
    {
        
        root->left = sentinel;
        delete removalNode;
        
    }
    
    else if (removalNode->right != sentinel && removalNode->left != sentinel)
    {
        removeNodeWithTwoChildren(removalNode); // private function, calls removeNodeWithFewerThanTwoChildren
    }
    
    else
    {
        removeNodeWithFewerThanTwoChildren(removalNode); // private function
    }
    
    return object;
    
}


template <typename T> // removes node with fewer than two children
void RBTree<T>::removeNodeWithFewerThanTwoChildren(RBNode<T> *v)
{
    
    RBNode<T> *x = v->parent;
    Color c = v->color;
    
    RBNode<T> *r; // internal child of v
    
    if (v->right == sentinel)
    {
        r = v->left;
    }
    
    else
    {
        r = v->right;
    }
    
    if (v == x->right) // replaces v with r, updates parent pointer
    {
        x->right = r;
        r->parent = x;
    }
    
    else
    {
        x->left = r;
        r->parent = x;
    }
        
    delete v;
    
    recolorOrRemedy(x, r, c);
    
}


template <typename T> // remove node with two children
void RBTree<T>::removeNodeWithTwoChildren(RBNode<T> *node)
{
    
    RBNode<T> *minNode = getMinNode(node->right);
    node->object = minNode->object;

    removeNodeWithFewerThanTwoChildren(minNode);
    
}


template <typename T> // private function to recolor node or remedy an imbalance
void RBTree<T>::recolorOrRemedy(RBNode<T> *x, RBNode<T> *r, Color c)
{
    
    if (c == BLACK)
    {
        
        if (r->color == RED) // case 0b
        {
            r->setBlack();
        }
        
        else
        {
            remedyDoubleBlack(x, r); // case 0a
        }
        
    }
    
}


template <typename T>
void RBTree<T>::remedyDoubleBlack(RBNode<T> *x, RBNode<T> *r)
{

    RBNode<T> *y = nullptr;

    if (r == r->parent->left)
    {
        y = r->parent->right; // y is right sibling of r
    }

    else
    {
        y = r->parent->left; // y is left sibling of r
    }

    if (x == root || y != sentinel) // do I need to check both roots !?!?!?
    {
        
        RBNode<T> *z = nullptr;

        if (y->color == RED) // case 3
        {
                        
            if (y == x->left)
            {
                z = y->left;
            }
            
            else
            {
                z = y->right;
            }
            
            y = restructure(z);
            y->setBlack();
            x->setRed();
            r->setBlack();
            
            remedyDoubleBlack(x, r);
            
        }
        
        else if (y->left->color == RED || y->right->color == RED) // case 1
        {
            
            if (y->left->color == RED)
            {
                z = y->left;
            }
            
            else
            {
                z = y->right;
            }
            
            Color c = x->color;
            x = restructure(z);
            x->color = c;
            
            x->left->setBlack();
            x->right->setBlack();
            r->setBlack();
            
        }
        
        else // case 2
        {
            
            r->setBlack();
            y->setRed();
            
            if (x->color == RED || x == root->left || x == root)
            {
                x->setBlack();
            }
            
            else
            {
                remedyDoubleBlack(x->parent, x);
            }
            
        }
        
    }
    
}


template <typename T>
RBNode<T> * RBTree<T>::getMinNode( RBNode<T> * toGet) const // private function to return the smallest node
{
    
    if (toGet->left != sentinel)
    {
        return getMinNode(toGet->left);
    }

    else
    {
        return toGet;
    }
    
}





// PREORDER TO LIST FUNCTIONS

template <typename T> // public function to preorder a tree onto a list
list< Position<T> > RBTree<T>::preorderToList() const
{
    
    list < Position<T> > preorderedList = preorderToList(root->left);
    
    return preorderedList; // returns a list of position objects
    
}


template <typename T> // private function to preoder nodes onto a list
list< Position<T> > RBTree<T>::preorderToList( RBNode<T> *thisNode ) const
{
    
    if (empty())
    {
        throw NoSuchObject("ERROR: Tree is empty!\n");
    }
    
    list < Position<T> > listObj; // makes a list of position objects to be accessed from main
        
    if (thisNode != sentinel)
    {
                
        Position<T> newPos;
        newPos.node = thisNode;
        
        listObj.push_back(newPos); // "visits" the node - pushes position node onto the list to be returned
        
        listObj.splice(listObj.end(), preorderToList(thisNode->left)); // recursively calls for left pointer
        listObj.splice(listObj.end(), preorderToList(thisNode->right)); // recursively calls for right pointer

    }
    
    return listObj;
    
}





#endif /* rbtree_h */
