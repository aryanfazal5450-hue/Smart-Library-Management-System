// gui/02_Books_Members.inc — related C++ functions grouped for viva.


// ===== makeBooks =====
// makeBooks — Qt GUI function. Included inside MainWindow in main.cpp.
    void makeBooks(){QVBoxLayout* v;stack->addWidget(page(&v));v->addWidget(heading("Book Inventory","Singly Linked List • Add / Search / Update / Delete"));auto* row=new QHBoxLayout;bookSearch=new QLineEdit;bookSearch->setPlaceholderText("Search books by title, author, category or ID");row->addWidget(bookSearch);auto* add=btn("+ Add Book");auto* edit=btn("Edit");auto* del=btn("Delete");for(auto* b:{add,edit,del})row->addWidget(b);v->addLayout(row);booksTable=table({"Book ID","Title","Author","Category","Total","Available"});v->addWidget(booksTable);connect(bookSearch,&QLineEdit::textChanged,this,[this]{refreshBooks();});connect(add,&QPushButton::clicked,this,[this]{bookForm(-1);});connect(edit,&QPushButton::clicked,this,[this]{int id=selectedId(booksTable);if(id<0)return message("Select a book first",false);bookForm(id);});connect(del,&QPushButton::clicked,this,[this]{int id=selectedId(booksTable);if(id<0)return message("Select a book first",false);if(db.hasLoanForBook(id)||db.reservations.hasBook(id))return message("Cannot delete a book with active loans or reservations",false);if(confirm("Delete selected book?")){db.books.remove(id);changed();}});}



// ===== bookForm =====
// bookForm — Qt GUI function. Included inside MainWindow in main.cpp.
    void bookForm(int id){Book old;bool edit=id>0;if(edit){auto* p=db.books.find(id);if(!p)return;old=*p;}QStringList inputs;
        if(!fieldDialog(this,edit?"Edit Book":"Add Book",{"Book ID","Title","Author","Category","Total Copies"},inputs,edit?QStringList{QString::number(id),qs(old.title),qs(old.author),qs(old.category),QString::number(old.total)}:QStringList{}))return;
        int bid=0,total=0;if(!validId(inputs[0],bid)||!validId(inputs[4],total)||inputs[1].isEmpty()||inputs[2].isEmpty()||inputs[3].isEmpty())return message("Enter positive ID, copies and all text fields",false);
        if(edit&&bid!=id)return message("Book ID cannot be changed",false);
        if(edit&&total<old.total-old.available)return message("Total copies cannot be below copies currently issued",false);
        Book b{bid,ss(inputs[1]),ss(inputs[2]),ss(inputs[3]),total,edit?total-(old.total-old.available):total};bool success=edit?db.books.update(id,b):db.books.add(b);if(!success)return message("Duplicate or missing book ID",false);changed();message(edit?"Book updated":"Book added");}



// ===== refreshBooks =====
// refreshBooks — Qt GUI function. Included inside MainWindow in main.cpp.
    void refreshBooks(){if(!booksTable)return;QString q=bookSearch->text().trimmed();booksTable->setRowCount(0);for(const auto& b:db.books.all()){QStringList r={QString::number(b.id),qs(b.title),qs(b.author),qs(b.category),QString::number(b.total),QString::number(b.available)};if(!q.isEmpty()&&!r.join(" ").contains(q,Qt::CaseInsensitive))continue;setRow(booksTable,booksTable->rowCount(),r);}}



// ===== makeMembers =====
// makeMembers — Qt GUI function. Included inside MainWindow in main.cpp.
    void makeMembers(){QVBoxLayout* v;stack->addWidget(page(&v));v->addWidget(heading("Library Members","Student records • Singly Linked List"));auto* row=new QHBoxLayout;studentSearch=new QLineEdit;studentSearch->setPlaceholderText("Search members by name / department / ID");row->addWidget(studentSearch);auto* add=btn("+ Add Member");auto* edit=btn("Edit");auto* del=btn("Delete");for(auto* b:{add,edit,del})row->addWidget(b);v->addLayout(row);studentsTable=table({"Member ID","Full Name","Department"});v->addWidget(studentsTable);connect(studentSearch,&QLineEdit::textChanged,this,[this]{refreshStudents();});connect(add,&QPushButton::clicked,this,[this]{memberForm(-1);});connect(edit,&QPushButton::clicked,this,[this]{int id=selectedId(studentsTable);if(id<0)return message("Select a member first",false);memberForm(id);});connect(del,&QPushButton::clicked,this,[this]{int id=selectedId(studentsTable);if(id<0)return message("Select a member first",false);if(db.hasLoanForStudent(id)||db.reservations.hasStudent(id))return message("Member has an active loan or reservation",false);if(confirm("Delete selected member?")){db.students.remove(id);changed();}});}



// ===== memberForm =====
// memberForm — Qt GUI function. Included inside MainWindow in main.cpp.
    void memberForm(int id){Student old;bool edit=id>0;if(edit){auto* p=db.students.find(id);if(!p)return;old=*p;}QStringList v;if(!fieldDialog(this,edit?"Edit Member":"Add Member",{"Member ID","Full Name","Department"},v,edit?QStringList{QString::number(id),qs(old.name),qs(old.department)}:QStringList{}))return;int number;if(!validId(v[0],number)||v[1].isEmpty()||v[2].isEmpty())return message("Enter valid ID, name and department",false);if(edit&&number!=id)return message("Member ID cannot be changed",false);Student s{number,ss(v[1]),ss(v[2])};if(!(edit?db.students.update(id,s):db.students.add(s)))return message("Duplicate or missing ID",false);changed();message(edit?"Member updated":"Member added");}



// ===== refreshStudents =====
// refreshStudents — Qt GUI function. Included inside MainWindow in main.cpp.
    void refreshStudents(){if(!studentsTable)return;QString q=studentSearch->text().trimmed();studentsTable->setRowCount(0);for(const auto& s:db.students.all()){QStringList r={QString::number(s.id),qs(s.name),qs(s.department)};if(!q.isEmpty()&&!r.join(" ").contains(q,Qt::CaseInsensitive))continue;setRow(studentsTable,studentsTable->rowCount(),r);}}



// ===== refreshCombos =====
// refreshCombos — Qt GUI function. Included inside MainWindow in main.cpp.
    void refreshCombos(){if(!issueBook)return;issueBook->clear();issueMember->clear();for(const auto& b:db.books.all())if(b.available>0)issueBook->addItem(QString("%1 — %2 (%3 left)").arg(b.id).arg(qs(b.title)).arg(b.available),b.id);for(const auto& s:db.students.all())issueMember->addItem(QString("%1 — %2").arg(s.id).arg(qs(s.name)),s.id);}

