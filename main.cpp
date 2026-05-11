#include <iostream>
#include "Signal.h"
#include <thread>

using namespace std;
using namespace evt;
int main(){
    Signal<int> battery;
    int id1=-1;
    id1 = battery.connect([&](int val){
        cout<<"Slot 1 : "<<val<<endl;
        battery.disconnect(id1); //disconnect from the same slot

    });
    battery.connect([](int val){
        cout<<"Slot 2 : "<<val<<endl;
    });

    thread t1([&](){battery.emit(10);});
    thread t2([&](){battery.emit(20);});
    thread t3([&](){battery.emit(30);});
    t1.join();
    t2.join();
    t3.join();

    //battery.emit(50);  //deadlock here 
    //battery.emit(30); //slot 1 is deleted 

    return 0;
}