#include "../src/structures.hpp"
#include <cassert>
#include <iostream>
int main(){
    Library x;
    assert(x.books.add({1,"DS","ABC","CS",2,2}));
    assert(!x.books.add({1,"DS","ABC","CS",2,2}));
    assert(x.books.find(1)&&x.books.find(1)->available==2);
    assert(x.students.add({2,"Sara","SE"}));
    std::string err;
    assert(x.issue(1,2,"2026-11-21",err));assert(x.books.find(1)->available==1);
    assert(!x.issue(1,2,"2026-11-21",err));
    assert(x.giveBack(1,"2026-11-21",err));assert(x.books.find(1)->available==2);
    assert(x.history.size()==2);assert(x.history.current()->action=="RETURNED");
    assert(x.history.previous()->action=="ISSUED");assert(x.history.next()->action=="RETURNED");
    assert(x.history.update(1,{1,1,2,"DEMO","2026-11-21"}));
    assert(x.history.find(1)->action=="DEMO");
    assert(x.history.remove(1));assert(x.history.size()==1);
    assert(x.staff.add({1,"Ali","Morning"}));assert(x.staff.add({2,"Sara","Evening"}));
    assert(x.staff.nextTurn()->id==1);assert(x.staff.nextTurn()->id==2);assert(x.staff.nextTurn()->id==1);
    assert(x.staff.setNextTurn(1));assert(x.staff.upcoming()->id==1);
    assert(!x.staff.setNextTurn(999));
    assert(x.staff.update(2,{2,"Sara Updated","Night"}));
    assert(x.staff.find(2)->name=="Sara Updated");
    assert(x.staff.remove(1));assert(x.staff.nextTurn()->id==2);assert(x.staff.remove(2));assert(!x.staff.nextTurn());
    assert(x.books.update(1,{1,"Data Structures","ABC","CS",3,3}));
    assert(x.books.find(1)->title=="Data Structures");
    assert(x.books.remove(1));assert(!x.books.find(1));
    std::cout<<"All linked-list / lending / rotation tests passed.\n";
}
