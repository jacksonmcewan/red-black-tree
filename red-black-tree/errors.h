
#ifndef errors_h
#define errors_h

#include <iostream>

using namespace std;


class NoSuchObject : public logic_error
{
public:
    NoSuchObject(string = "ERROR: object not found!");
};

class DuplicateObject : public logic_error
{
public:
    DuplicateObject(string = "ERROR: duplicate object!");
};

class IllegalState : public logic_error
{
public:
    IllegalState(string = "ERROR: illegal state!");
};

NoSuchObject::NoSuchObject(string msg) : logic_error (msg)
{
    
}

DuplicateObject::DuplicateObject(string msg) : logic_error (msg)
{
    
}

IllegalState::IllegalState(string msg) : logic_error (msg)
{
    
}



#endif /* errors_h */
