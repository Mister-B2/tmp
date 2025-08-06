/* pro aim: */

#include <iostream>
#include <string>
#include <string.h>
#include <vector>
#include <map>

using namespace std;

class Base{

public:
    Base()
    {

    }

    int a;
    int y;
};

class Drived: public Base{
public:
    Drived()
    {

    }

    Drived(const Drived &rhs)
    {

    }
    
    Drived & operator = (const Drived &rhs){
        if (this != &rhs){
            b = rhs.b;
        }
        return *this;
    }

    int b;
};

int main()
{

    //Base base;
    //cout << base.a << endl;
    Drived drived;
    cout << drived.a<< ' ' << drived.y  << ' ' <<drived.b << endl;
    
    Drived drived2;
    drived2 = drived;

    cout << drived2.a << ' ' << drived.y  << ' '<<drived2.b << endl;
    return 0;
}


