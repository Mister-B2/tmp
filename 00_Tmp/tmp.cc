#include <iostream>
#include <string>
#include <memory>
using namespace std;


int main(){
    auto_ptr<int> a(new int(1));
    cout   << *a << " " << a.get() << endl;
    auto_ptr<int> b = a;
    cout  << *b << " " << b.get() << endl;

    unique_ptr<int> aa(new int(2));
    cout  << *aa << " " << aa.get() << endl;
    unique_ptr<int> bb = std::move(aa);
    cout  << *bb << " " << bb.get() << endl;

    if (a.get() != NULL){
        *a =100;
        cout << "aa != NULL a = " << *a  << endl;
    }
    else {
        cout << "a == NULL" << endl;
    }



    if (aa.get() != NULL){
        *aa = 100;
        cout << "aa != NULL aa = " << *aa << endl;
    }
    else {
        cout << "aa == NULL" << endl;
    }


    cout << "aa = " << *aa << endl;

    cout << "a = " << *a << endl;
}
