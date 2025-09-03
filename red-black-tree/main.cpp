
#include "main.h"

int main(int argc, const char * argv[])
{
    try
    {

       
    }
    
    // CATCH BLOCKS
    
    catch (NoSuchObject &e) // catch block for NoSuchObject
    {
        cout << e.what() << endl;
    }

    catch (DuplicateObject &e) // catch block for DuplicateObject
    {
        cout << e.what() << endl;
    }
    
    catch (IllegalState &e) // catch block for IllegalState
    {
        cout << e.what() << endl;
    }
    
    catch (...)
    {
        cout << "UNKNOWN ERROR CAUGHT IN MAIN.CPP\n";
    }
    
}

