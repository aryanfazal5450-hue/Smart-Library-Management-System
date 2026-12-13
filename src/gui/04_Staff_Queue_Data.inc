// gui/04_Staff_Queue_Data.inc — related C++ functions grouped for viva.


// ===== makeStaff =====
// makeStaff — Qt GUI function. Included inside MainWindow in main.cpp.
    void makeStaff(){
        QVBoxLayout* v;stack->addWidget(page(&v));
        v->addWidget(heading("Librarian Management","Circular Linked List • Add / Search / Update / Delete"));
        auto* row=new QHBoxLayout;
        staffSearch=new QLineEdit;
        staffSearch->setPlaceholderText("Search staff by ID, name or shift");
        row->addWidget(staffSearch);
        auto* add=btn("+ Add Staff");auto* edit=btn("Edit");auto* del=btn("Delete");
        for(auto* b:{add,edit,del})row->addWidget(b);
        v->addLayout(row);
        staffTable=table({"Staff ID","Name","Shift"});v->addWidget(staffTable);
        connect(staffSearch,&QLineEdit::textChanged,this,[this]{refreshStaff();});
        connect(add,&QPushButton::clicked,this,[this]{staffForm(-1);});
        connect(edit,&QPushButton::clicked,this,[this]{int id=selectedId(staffTable);if(id<0)return message("Select staff first",false);staffForm(id);});
        connect(del,&QPushButton::clicked,this,[this]{int id=selectedId(staffTable);if(id<0)return message("Select staff first",false);if(confirm("Delete selected staff?")){db.staff.remove(id);changed();message("Staff member deleted");}});
    }



// ===== staffForm =====
// staffForm — Qt GUI function. Included inside MainWindow in main.cpp.
    void staffForm(int id){Staff old;bool edit=id>0;if(edit){auto* p=db.staff.find(id);if(!p)return;old=*p;}QStringList v;if(!fieldDialog(this,edit?"Edit Librarian":"Add Librarian",{"Staff ID","Name","Shift"},v,edit?QStringList{QString::number(id),qs(old.name),qs(old.shift)}:QStringList{}))return;int number;if(!validId(v[0],number)||v[1].isEmpty()||v[2].isEmpty())return message("Valid ID, name and shift required",false);if(edit&&number!=id)return message("Staff ID cannot be changed",false);Staff s{number,ss(v[1]),ss(v[2])};if(!(edit?db.staff.update(id,s):db.staff.add(s)))return message("Duplicate or missing ID",false);changed();message(edit?"Staff updated":"Staff added");}



// ===== makeRotation =====
// makeRotation — Qt GUI function. Included inside MainWindow in main.cpp.
    void makeRotation(){QVBoxLayout* v;stack->addWidget(page(&v));v->addWidget(heading("Duty Rotation","Circular linked list • Round-robin librarian selection"));rotationInfo=new QLabel;rotationInfo->setObjectName("metric");rotationInfo->setMinimumHeight(85);v->addWidget(rotationInfo);auto* go=btn("Assign Next Librarian →");v->addWidget(go);auto* label=new QLabel("Each click uses the circular node's next pointer.\nAfter the final librarian, the cycle automatically returns to the first.");label->setWordWrap(true);v->addWidget(label);v->addStretch();connect(go,&QPushButton::clicked,this,[this]{auto* s=db.staff.nextTurn();if(!s)return message("Add a librarian first",false);message("Duty assigned to: "+qs(s->name));save();refresh();});}



// ===== makeReservations =====
// makeReservations — Qt GUI function. Included inside MainWindow in main.cpp.
    void makeReservations(){
        QVBoxLayout* v;stack->addWidget(page(&v));
        v->addWidget(heading("Book Reservations & Waiting Queue","Manual C++ FIFO queue • Front / Rear nodes • First waiting member gets priority"));
        auto* formBox=new QGroupBox("Join a waiting list");
        auto* form=new QFormLayout(formBox);
        reserveBook=new QComboBox;reserveMember=new QComboBox;
        form->addRow("Book",reserveBook);form->addRow("Member",reserveMember);
        auto* join=btn("Join Waiting Queue");form->addRow(join);v->addWidget(formBox);
        auto* note=new QLabel("If no copies are available, a member can join the waiting list. Once a copy is returned, use 'Issue Next Waiting' to give it to the first waiting member. Other members cannot bypass the queue.");
        note->setWordWrap(true);v->addWidget(note);
        reservationsTable=table({"Queue ID","Book ID","Book Title","Member ID","Member","Joined","Position"});
        v->addWidget(reservationsTable);
        auto* actions=new QHBoxLayout;
        auto* issueNext=btn("Issue Next Waiting");auto* cancel=btn("Cancel Selected Reservation");
        actions->addWidget(issueNext);actions->addWidget(cancel);actions->addStretch();v->addLayout(actions);
        connect(join,&QPushButton::clicked,this,[this]{
            if(reserveBook->currentIndex()<0||reserveMember->currentIndex()<0)return message("Select a valid book and member",false);
            std::string error;
            if(!db.waitForBook(reserveBook->currentData().toInt(),reserveMember->currentData().toInt(),ss(QDate::currentDate().toString(Qt::ISODate)),error))return message(qs(error),false);
            changed();message("Member added to the waiting queue");
        });
        connect(issueNext,&QPushButton::clicked,this,[this]{
            int row=reservationsTable->currentRow();
            if(row<0)return message("Select a waiting-list row first",false);
            int bookId=reservationsTable->item(row,1)->text().toInt();
            std::string error;
            if(!db.issueNextReservation(bookId,ss(QDate::currentDate().toString(Qt::ISODate)),error))return message(qs(error),false);
            changed();message("Book issued to first waiting member");
        });
        connect(cancel,&QPushButton::clicked,this,[this]{
            int id=selectedId(reservationsTable);
            if(id<0)return message("Select a reservation first",false);
            if(!confirm("Cancel selected waiting reservation?"))return;
            if(!db.reservations.remove(id))return message("Reservation not found",false);
            changed();message("Reservation cancelled");
        });
    }



// ===== refreshReservations =====
// refreshReservations — Qt GUI function. Included inside MainWindow in main.cpp.
    void refreshReservations(){
        if(!reservationsTable)return;
        reservationsTable->setRowCount(0);
        for(const auto& r:db.reservations.all()){
            int position=0;
            for(const auto& other:db.reservations.all()){
                if(other.bookId==r.bookId)++position;
                if(other.id==r.id)break;
            }
            const Book* book=db.books.find(r.bookId);
            const Student* student=db.students.find(r.studentId);
            setRow(reservationsTable,reservationsTable->rowCount(),{
                QString::number(r.id),QString::number(r.bookId),book?qs(book->title):"Unknown",
                QString::number(r.studentId),student?qs(student->name):"Unknown",qs(r.date),QString::number(position)
            });
        }
        if(reserveBook){
            int selectedBook=reserveBook->currentData().toInt();
            int selectedStudent=reserveMember->currentData().toInt();
            reserveBook->clear();reserveMember->clear();
            for(const auto& b:db.books.all())reserveBook->addItem(QString("%1 — %2 (%3 available)").arg(b.id).arg(qs(b.title)).arg(b.available),b.id);
            for(const auto& s:db.students.all())reserveMember->addItem(QString("%1 — %2").arg(s.id).arg(qs(s.name)),s.id);
            int bi=reserveBook->findData(selectedBook),si=reserveMember->findData(selectedStudent);
            if(bi>=0)reserveBook->setCurrentIndex(bi);
            if(si>=0)reserveMember->setCurrentIndex(si);
        }
    }



// ===== refreshStaff =====
// refreshStaff — Qt GUI function. Included inside MainWindow in main.cpp.
    void refreshStaff(){if(!staffTable)return;QString q=staffSearch?staffSearch->text().trimmed():QString();staffTable->setRowCount(0);for(const auto& s:db.staff.all()){QStringList r={QString::number(s.id),qs(s.name),qs(s.shift)};if(!q.isEmpty()&&!r.join(" ").contains(q,Qt::CaseInsensitive))continue;setRow(staffTable,staffTable->rowCount(),r);}}



// ===== refresh =====
// refresh — Qt GUI function. Included inside MainWindow in main.cpp.
    void refresh(){if(!stack)return;refreshBooks();refreshStudents();refreshLoans();refreshHistory();refreshStaff();refreshCombos();refreshReservations();refreshOverview();}



// ===== changed =====
// changed — Qt GUI function. Included inside MainWindow in main.cpp.
    void changed(){save();refresh();}



// ===== seed =====
// seed — Qt GUI function. Included inside MainWindow in main.cpp.
    void seed(){db.books.add({101,"Data Structures","Mark Allen Weiss","Computing",5,5});db.books.add({102,"Computer Networks","Andrew Tanenbaum","Computing",3,3});db.books.add({103,"Clean Code","Robert C. Martin","Software",4,4});db.books.add({104,"Database Systems","Elmasri & Navathe","Database",2,2});db.students.add({201,"Ayesha Khan","Software Engineering"});db.students.add({202,"Hamza Ali","Computer Science"});db.students.add({203,"Sara Ahmed","Software Engineering"});db.staff.add({301,"Bilal","Morning"});db.staff.add({302,"Fatima","Evening"});db.staff.add({303,"Usman","Afternoon"});std::string err;db.issue(101,201,"2026-11-20",err);db.issue(103,202,"2026-11-20",err);save();}



// ===== save =====
// save — Qt GUI function. Included inside MainWindow in main.cpp.
    void save(){QJsonObject root;QJsonArray books,students,loans,history,staff,reservations;
        for(const auto& b:db.books.all())books.append(QJsonObject{{"id",b.id},{"title",qs(b.title)},{"author",qs(b.author)},{"category",qs(b.category)},{"total",b.total},{"available",b.available}});
        for(const auto& s:db.students.all())students.append(QJsonObject{{"id",s.id},{"name",qs(s.name)},{"department",qs(s.department)}});
        for(const auto& l:db.loans.all())loans.append(QJsonObject{{"id",l.id},{"book",l.bookId},{"student",l.studentId},{"date",qs(l.date)}});
        for(const auto& t:db.history.all())history.append(QJsonObject{{"id",t.id},{"book",t.bookId},{"student",t.studentId},{"action",qs(t.action)},{"date",qs(t.date)}});
        for(const auto& s:db.staff.all())staff.append(QJsonObject{{"id",s.id},{"name",qs(s.name)},{"shift",qs(s.shift)}});
        for(const auto& r:db.reservations.all())reservations.append(QJsonObject{{"id",r.id},{"book",r.bookId},{"student",r.studentId},{"date",qs(r.date)}});
        root["reservations"]=reservations;root["nextReservationId"]=db.nextReservationId;
        root["books"]=books;root["students"]=students;root["loans"]=loans;root["history"]=history;root["staff"]=staff;root["nextLoanId"]=db.nextLoanId;root["nextTransactionId"]=db.nextTransactionId;root["nextStaffTurnId"]=db.staff.upcoming()?db.staff.upcoming()->id:0;
        QSaveFile f(storage);if(f.open(QIODevice::WriteOnly)){f.write(QJsonDocument(root).toJson());if(!f.commit())statusBar()->showMessage("Warning: save failed: " + f.errorString(),10000);}else statusBar()->showMessage("Warning: cannot open data file for saving",10000);}



// ===== load =====
// load — Qt GUI function. Included inside MainWindow in main.cpp.
    void load(){QFile f(storage);if(!f.open(QIODevice::ReadOnly))return;QJsonParseError error;QJsonDocument doc=QJsonDocument::fromJson(f.readAll(),&error);if(error.error!=QJsonParseError::NoError||!doc.isObject())return;auto r=doc.object();
        for(auto v:r["books"].toArray()){auto o=v.toObject();db.books.add({o["id"].toInt(),ss(o["title"].toString()),ss(o["author"].toString()),ss(o["category"].toString()),o["total"].toInt(),o["available"].toInt()});}
        for(auto v:r["students"].toArray()){auto o=v.toObject();db.students.add({o["id"].toInt(),ss(o["name"].toString()),ss(o["department"].toString())});}
        for(auto v:r["loans"].toArray()){auto o=v.toObject();db.loans.add({o["id"].toInt(),o["book"].toInt(),o["student"].toInt(),ss(o["date"].toString())});}
        for(auto v:r["history"].toArray()){auto o=v.toObject();db.history.add({o["id"].toInt(),o["book"].toInt(),o["student"].toInt(),ss(o["action"].toString()),ss(o["date"].toString())});}
        for(auto v:r["staff"].toArray()){auto o=v.toObject();db.staff.add({o["id"].toInt(),ss(o["name"].toString()),ss(o["shift"].toString())});}
        for(auto v:r["reservations"].toArray()){
            auto o=v.toObject();db.reservations.enqueue({o["id"].toInt(),o["book"].toInt(),o["student"].toInt(),ss(o["date"].toString())});
        }
        db.nextReservationId=r["nextReservationId"].toInt(1);
        for(const auto& res:db.reservations.all())db.nextReservationId=std::max(db.nextReservationId,res.id+1);
        db.staff.setNextTurn(r["nextStaffTurnId"].toInt(0));
        db.nextLoanId=r["nextLoanId"].toInt(1);db.nextTransactionId=r["nextTransactionId"].toInt(1);
        for(const auto& l:db.loans.all())db.nextLoanId=std::max(db.nextLoanId,l.id+1);for(const auto& t:db.history.all())db.nextTransactionId=std::max(db.nextTransactionId,t.id+1);
    }

