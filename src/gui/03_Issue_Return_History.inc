// gui/03_Issue_Return_History.inc — related C++ functions grouped for viva.


// ===== makeIssue =====
// makeIssue — Qt GUI function. Included inside MainWindow in main.cpp.
    void makeIssue(){QVBoxLayout* v;stack->addWidget(page(&v));v->addWidget(heading("Issue a Book","Check availability and record a new loan"));auto* grp=new QGroupBox("New issue");auto* form=new QFormLayout(grp);issueBook=new QComboBox;issueMember=new QComboBox;form->addRow("Available book",issueBook);form->addRow("Library member",issueMember);auto* go=btn("Issue Selected Book");form->addRow(go);v->addWidget(grp);auto* notice=new QLabel("Validation prevents unavailable books, invalid members, and duplicate active loans.\nA successful issue reduces available copies and creates a doubly linked history node.");notice->setWordWrap(true);v->addWidget(notice);v->addStretch();connect(go,&QPushButton::clicked,this,[this]{if(issueBook->currentIndex()<0||issueMember->currentIndex()<0)return message("Select book and member first",false);std::string err;if(!db.issue(issueBook->currentData().toInt(),issueMember->currentData().toInt(),ss(QDate::currentDate().toString(Qt::ISODate)),err))return message(qs(err),false);changed();message("Book issued successfully");});}



// ===== makeReturn =====
// makeReturn — Qt GUI function. Included inside MainWindow in main.cpp.
    void makeReturn(){QVBoxLayout* v;stack->addWidget(page(&v));v->addWidget(heading("Return a Book","Active loans • Return safely and restore stock"));loansTable=table({"Loan ID","Book ID","Book Title","Member ID","Member Name","Issued On"});v->addWidget(loansTable);auto* go=btn("Return Selected Loan");v->addWidget(go);v->addStretch();connect(go,&QPushButton::clicked,this,[this]{int id=selectedId(loansTable);if(id<0)return message("Select a loan first",false);if(!confirm("Return this book?"))return;std::string err;if(!db.giveBack(id,ss(QDate::currentDate().toString(Qt::ISODate)),err))return message(qs(err),false);changed();message("Book returned successfully");});}



// ===== makeHistory =====
// makeHistory — Qt GUI function. Included inside MainWindow in main.cpp.
    void makeHistory(){
        QVBoxLayout* v;stack->addWidget(page(&v));
        v->addWidget(heading("Transaction History","Doubly Linked List • Previous / Next • Search / Update / Delete"));
        auto* findRow=new QHBoxLayout;
        historySearch=new QLineEdit;
        historySearch->setPlaceholderText("Search by transaction ID, book ID, member ID, action or date");
        findRow->addWidget(historySearch);
        auto* manual=btn("+ Add Demo Transaction");
        auto* edit=btn("Edit Selected");
        auto* del=btn("Delete Selected");
        findRow->addWidget(manual);findRow->addWidget(edit);findRow->addWidget(del);
        v->addLayout(findRow);
        auto* controls=new QHBoxLayout;
        auto* back=btn("← Previous");auto* forward=btn("Next →");auto* newest=btn("Latest");
        for(auto* b:{back,forward,newest})controls->addWidget(b);
        v->addLayout(controls);
        historyCurrent=new QLabel;historyCurrent->setMinimumHeight(75);historyCurrent->setObjectName("metric");
        v->addWidget(historyCurrent);
        historyTable=table({"Transaction ID","Action","Book ID","Member ID","Date"});v->addWidget(historyTable);
        auto* note=new QLabel("Manual transactions are labelled DEMO. Editing or deleting transaction history is provided to demonstrate DLL pointer operations; normal Issue/Return generates genuine transactions automatically.");
        note->setWordWrap(true);note->setStyleSheet("color:#697b96;font-size:11px;");v->addWidget(note);
        connect(historySearch,&QLineEdit::textChanged,this,[this]{refreshHistory();});
        connect(back,&QPushButton::clicked,this,[this]{db.history.previous();refreshHistory();});
        connect(forward,&QPushButton::clicked,this,[this]{db.history.next();refreshHistory();});
        connect(newest,&QPushButton::clicked,this,[this]{db.history.newest();refreshHistory();});
        connect(manual,&QPushButton::clicked,this,[this]{historyForm(-1);});
        connect(edit,&QPushButton::clicked,this,[this]{int id=selectedId(historyTable);if(id<0)return message("Select a history record first",false);historyForm(id);});
        connect(del,&QPushButton::clicked,this,[this]{int id=selectedId(historyTable);if(id<0)return message("Select a history record first",false);auto* tr=db.history.find(id);if(!tr)return message("Transaction not found",false);if(tr->action!="DEMO")return message("Only DEMO transactions can be deleted; actual issue/return history is protected",false);if(confirm("Delete selected DEMO transaction?")){db.history.remove(id);changed();message("Demo history record deleted");}});
    }



// ===== historyForm =====
// historyForm — Qt GUI function. Included inside MainWindow in main.cpp.
    void historyForm(int id){
        bool edit=id>0;Transaction old;
        if(edit){auto* p=db.history.find(id);if(!p)return message("Transaction not found",false);old=*p;if(old.action!="DEMO")return message("Only DEMO transactions can be edited; genuine history is protected",false);}
        QStringList values;
        if(!fieldDialog(this,edit?"Edit Demo Transaction":"Add Demo Transaction",{"Transaction ID","Book ID","Member ID","Date (YYYY-MM-DD)"},values,
            edit?QStringList{QString::number(old.id),QString::number(old.bookId),QString::number(old.studentId),qs(old.date)}:QStringList{QString::number(db.nextTransactionId),"","",QDate::currentDate().toString(Qt::ISODate)}))return;
        int tid=0,bid=0,sid=0;
        if(!validId(values[0],tid)||!validId(values[1],bid)||!validId(values[2],sid))return message("IDs must be positive integers",false);
        QDate date=QDate::fromString(values[3],Qt::ISODate);
        if(!date.isValid()||date.toString(Qt::ISODate)!=values[3])return message("Enter date in YYYY-MM-DD format",false);
        if(edit&&tid!=id)return message("Transaction ID cannot be changed",false);
        if(!db.books.find(bid)||!db.students.find(sid))return message("Book or member ID does not exist",false);
        Transaction tr{tid,bid,sid,"DEMO",ss(values[3])};
        if(!(edit?db.history.update(id,tr):db.history.add(tr)))return message("Duplicate transaction ID or missing record",false);
        db.nextTransactionId=std::max(db.nextTransactionId,tid+1);
        changed();message(edit?"Demo transaction updated":"Demo transaction added");
    }



// ===== refreshLoans =====
// refreshLoans — Qt GUI function. Included inside MainWindow in main.cpp.
    void refreshLoans(){if(!loansTable)return;loansTable->setRowCount(0);for(const auto& l:db.loans.all()){const Book* b=db.books.find(l.bookId);const Student* s=db.students.find(l.studentId);setRow(loansTable,loansTable->rowCount(),{QString::number(l.id),QString::number(l.bookId),b?qs(b->title):"Unknown",QString::number(l.studentId),s?qs(s->name):"Unknown",qs(l.date)});}}



// ===== refreshHistory =====
// refreshHistory — Qt GUI function. Included inside MainWindow in main.cpp.
    void refreshHistory(){if(!historyTable)return;historyTable->setRowCount(0);QString q=historySearch?historySearch->text().trimmed():QString();for(const auto& t:db.history.all()){QStringList r={QString::number(t.id),qs(t.action),QString::number(t.bookId),QString::number(t.studentId),qs(t.date)};if(!q.isEmpty()&&!r.join(" ").contains(q,Qt::CaseInsensitive))continue;setRow(historyTable,historyTable->rowCount(),r);}auto* c=db.history.current();historyCurrent->setText(c?QString("<b>Selected transaction #%1</b>   %2  •  Book %3  •  Member %4  •  %5").arg(c->id).arg(qs(c->action)).arg(c->bookId).arg(c->studentId).arg(qs(c->date)):"No transactions yet. Issue or return a book first.");}

