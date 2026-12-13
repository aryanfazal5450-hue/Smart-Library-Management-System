#include "../src/structures.hpp"
#include <cassert>
#include <iostream>
int main(){
    Library lib;
    assert(lib.books.add({101,"Data Structures","Author","CS",1,1}));
    assert(lib.students.add({201,"Ali","SE"}));
    assert(lib.students.add({202,"Sara","SE"}));
    assert(lib.students.add({203,"Hamza","SE"}));
    std::string error;
    assert(!lib.waitForBook(101,202,"2026-12-03",error)); // available: direct issue
    assert(lib.issue(101,201,"2026-12-03",error));
    assert(lib.books.find(101)->available==0);
    assert(lib.waitForBook(101,202,"2026-12-03",error));
    assert(lib.waitForBook(101,203,"2026-12-03",error));
    assert(!lib.waitForBook(101,202,"2026-12-03",error));
    assert(lib.reservations.size()==2);
    assert(lib.reservations.firstForBook(101)->studentId==202);
    assert(lib.giveBack(1,"2026-12-04",error));
    assert(!lib.issue(101,203,"2026-12-04",error)); // no queue jumping
    assert(lib.issueNextReservation(101,"2026-12-04",error));
    assert(lib.books.find(101)->available==0);
    assert(lib.reservations.size()==1);
    assert(lib.reservations.firstForBook(101)->studentId==203);
    assert(!lib.issueNextReservation(101,"2026-12-04",error)); // no copies available
    assert(lib.giveBack(2,"2026-12-05",error));
    assert(lib.issueNextReservation(101,"2026-12-05",error));
    assert(!lib.reservations.hasBook(101));
    assert(lib.reservations.size()==0);
    assert(lib.history.size()==5);
    assert(lib.giveBack(3,"2026-12-06",error));
    assert(lib.books.find(101)->available==1);
    // Cancellation including tail, middle, head of an interleaved queue
    assert(lib.books.add({102,"Algorithms","Author","CS",0,0}));
    assert(lib.waitForBook(102,201,"2026-12-03",error));
    assert(lib.waitForBook(102,202,"2026-12-03",error));
    assert(lib.waitForBook(102,203,"2026-12-03",error));
    auto all=lib.reservations.all();
    assert(all.size()==3);
    assert(lib.reservations.remove(all[1].id));
    assert(lib.reservations.size()==2);
    assert(lib.reservations.remove(all[2].id));
    assert(lib.reservations.remove(all[0].id));
    assert(lib.reservations.size()==0);
    assert(!lib.reservations.remove(10000));
    assert(lib.books.add({103,"Networks","Author","CS",0,0}));
    assert(lib.waitForBook(102,201,"2026-12-03",error));
    assert(lib.waitForBook(103,202,"2026-12-03",error));
    assert(lib.waitForBook(102,203,"2026-12-03",error));
    assert(lib.reservations.firstForBook(102)->studentId==201);
    assert(lib.reservations.firstForBook(103)->studentId==202);
    assert(lib.reservations.hasStudent(203));
    lib.reservations.clear();
    assert(lib.reservations.size()==0);
    std::cout<<"All reservation FIFO and issue/return integration tests passed.\n";
}
