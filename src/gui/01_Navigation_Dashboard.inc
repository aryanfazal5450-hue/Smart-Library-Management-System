// gui/01_Navigation_Dashboard.inc — related C++ functions grouped for viva.


// ===== message =====
// message — Qt GUI function.
    void message(const QString& text,bool ok=true){QMessageBox::information(this,ok?"Success":"Please check",text);statusBar()->showMessage(text,6000);}



// ===== confirm =====
// confirm — Qt GUI function.
    bool confirm(const QString& t){return QMessageBox::question(this,"Confirm",t)==QMessageBox::Yes;}



// ===== buildUi =====
// buildUi — Qt GUI function.
    void buildUi(){
        setStyleSheet(R"(
          QMainWindow,QWidget#main{background:#f3f6fb;color:#17223b}QWidget{font-family:'Segoe UI';font-size:13px;color:#17223b}
          QFrame#side{background:#172842}QFrame#side QPushButton{color:#e4edf8;text-align:left;padding-left:19px;border:none;border-radius:8px;background:transparent;font-size:13px;min-height:40px}
          QFrame#side QPushButton:hover{background:#29415f}QFrame#side QPushButton[active="true"]{background:#2563eb;color:white;font-weight:bold}
          QPushButton{background:#2563eb;color:white;border-radius:8px;padding:8px 15px;font-weight:600}
          QPushButton:hover{background:#1d4ed8}QLineEdit,QComboBox{background:white;border:1px solid #d9e1ee;border-radius:7px;padding:9px}
          QTableWidget{background:white;alternate-background-color:#f7faff;border:1px solid #dbe4f0;border-radius:10px;gridline-color:#ebeff6}
          QHeaderView::section{background:#e9f0fb;padding:11px;border:none;font-weight:700}
          QGroupBox{background:white;border:1px solid #dde5f1;border-radius:10px;margin-top:12px;padding:14px;font-weight:600}
          QGroupBox::title{subcontrol-origin:margin;left:16px;padding:0 4px}QLabel#metric{background:white;border:1px solid #dce5f2;border-radius:12px;padding:22px;font-size:18px}
        )");
        auto* central=new QWidget;central->setObjectName("main");setCentralWidget(central);auto* h=new QHBoxLayout(central);h->setContentsMargins(0,0,0,0);h->setSpacing(0);
        auto* side=new QFrame;side->setObjectName("side");side->setFixedWidth(246);auto* sv=new QVBoxLayout(side);sv->setContentsMargins(12,22,12,18);sv->setSpacing(6);
        auto* logo=new QLabel("📚  LibraFlow PRO");logo->setStyleSheet("color:white;font-size:19px;font-weight:bold;padding:10px 3px 14px");logo->setMinimumHeight(58);sv->addWidget(logo);
        for(int i=0;i<names.size();++i){auto* b=btn(QString("%1  %2").arg(QStringList{"▦","▤","♙","➕","↩","⇄","♟","⟳","☷","▥"}[i],names[i]));b->setProperty("active",false);sv->addWidget(b);nav<<b;connect(b,&QPushButton::clicked,this,[this,i]{showPage(i);});}
        sv->addStretch();auto* foot=new QLabel("C++ 17 • Qt Widgets\nManual linked lists");foot->setStyleSheet("color:#b5c8e2;padding:10px");sv->addWidget(foot);h->addWidget(side);
        stack=new QStackedWidget;h->addWidget(stack,1);
        makeDashboard();makeBooks();makeMembers();makeIssue();makeReturn();makeHistory();makeStaff();makeRotation();makeReservations();makeReports();showPage(0);
    }



// ===== showPage =====
// showPage — Qt GUI function.
    void showPage(int i){stack->setCurrentIndex(i);for(int j=0;j<nav.size();++j){nav[j]->setProperty("active",j==i);nav[j]->style()->unpolish(nav[j]);nav[j]->style()->polish(nav[j]);}refresh();}



// ===== makeDashboard =====
// makeDashboard — Qt GUI function. Included inside MainWindow in main.cpp.
    void makeDashboard(){
        QVBoxLayout* v;
        // Dashboard content lives inside a scroll area so it never gets clipped
        // on smaller screens or high-DPI Windows display scaling.
        auto* root=page(&v);
        auto* scroll=new QScrollArea;
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        scroll->setWidget(root);
        stack->addWidget(scroll);
        v->setSpacing(17);
        v->setContentsMargins(28,24,28,24);
        root->setMinimumWidth(830);

        // Hero area: professional welcome header with a library illustration-style accent.
        auto* hero=new QFrame;
        hero->setObjectName("dashboardHero");
        hero->setStyleSheet("QFrame#dashboardHero{background:#152b50;border-radius:18px;}");
        hero->setMinimumHeight(119);
        auto* heroRow=new QHBoxLayout(hero);
        heroRow->setContentsMargins(26,18,24,18);
        auto* heroText=new QVBoxLayout;
        auto* eyebrow=new QLabel("LIBRAFLOW  /  CONTROL CENTER");
        eyebrow->setStyleSheet("color:#99bffb;font-size:10px;font-weight:800;letter-spacing:1px;background:transparent;");
        heroText->addWidget(eyebrow);
        auto* welcome=new QLabel("Good to see you at the library!");
        welcome->setStyleSheet("color:#ffffff;font-size:23px;font-weight:750;background:transparent;");
        heroText->addWidget(welcome);
        auto* intro=new QLabel("Monitor inventory, manage lending, and keep your library moving.");
        intro->setStyleSheet("color:#c0d5f5;font-size:12px;background:transparent;");
        heroText->addWidget(intro);
        heroRow->addLayout(heroText,1);
        auto* heroArt=new QLabel("📚");
        heroArt->setAlignment(Qt::AlignCenter);
        heroArt->setFixedSize(78,78);
        heroArt->setStyleSheet("background:#294777;border:1px solid #3c5990;border-radius:18px;color:white;font-size:35px;");
        heroRow->addWidget(heroArt);
        v->addWidget(hero);

        auto* section=new QLabel("OVERVIEW  •  LIVE STATISTICS");
        section->setStyleSheet("font-size:11px;font-weight:800;color:#64748b;letter-spacing:1px;");
        v->addWidget(section);

        auto* cards=new QHBoxLayout;
        cards->setSpacing(12);
        auto addCard=[&](const QString& label,const QString& icon,const QString& color,QLabel*& value,const QString& subtitle){
            auto* frame=new QFrame;
            frame->setObjectName("dashboardCard");
            frame->setStyleSheet("QFrame#dashboardCard{background:#ffffff;border:1px solid #dce6f4;border-radius:14px;}");
            auto* layout=new QVBoxLayout(frame);
            layout->setContentsMargins(17,14,17,14);
            layout->setSpacing(5);
            auto* top=new QHBoxLayout;
            auto* lab=new QLabel(label);
            lab->setStyleSheet("color:#566680;font-weight:650;font-size:12px;background:transparent;");
            top->addWidget(lab);
            top->addStretch();
            auto* glyph=new QLabel(icon);
            glyph->setAlignment(Qt::AlignCenter);
            glyph->setFixedSize(33,33);
            glyph->setStyleSheet("background:"+color+";color:#ffffff;border-radius:9px;font-size:16px;");
            top->addWidget(glyph);
            layout->addLayout(top);
            value=new QLabel("0");
            value->setStyleSheet("color:#172842;font-size:31px;font-weight:800;background:transparent;");
            layout->addWidget(value);
            auto* hint=new QLabel(subtitle);
            hint->setStyleSheet("color:#8491a5;font-size:11px;background:transparent;");
            layout->addWidget(hint);
            frame->setMinimumHeight(142);
            cards->addWidget(frame,1);
        };
        addCard("Book Titles","▣","#2563eb",dashTitles,"Unique catalog entries");
        addCard("Total Copies","▤","#7c3aed",dashCopies,"Copies in inventory");
        addCard("Available","✓","#059669",dashAvailable,"Ready to borrow");
        addCard("Issued","↗","#ea580c",dashIssued,"Currently on loan");
        v->addLayout(cards);

        auto* lower=new QHBoxLayout;
        lower->setSpacing(14);
        auto* left=new QVBoxLayout;
        left->setSpacing(12);
        auto* right=new QVBoxLayout;
        right->setSpacing(12);

        auto* activity=new QFrame;
        activity->setObjectName("dashboardPanel");
        activity->setStyleSheet("QFrame#dashboardPanel{background:#ffffff;border:1px solid #dce6f4;border-radius:14px;}");
        auto* aLayout=new QVBoxLayout(activity);
        aLayout->setContentsMargins(18,15,18,16);
        aLayout->setSpacing(10);
        auto* aHead=new QHBoxLayout;
        auto* at=new QLabel("Recent Transactions");
        at->setStyleSheet("font-size:16px;font-weight:750;color:#192b48;background:transparent;");
        aHead->addWidget(at);
        aHead->addStretch();
        auto* allHistory=btn("View History  →");
        allHistory->setStyleSheet("background:#edf4ff;color:#2050a1;border-radius:8px;padding:7px 12px;font-size:11px;");
        aHead->addWidget(allHistory);
        connect(allHistory,&QPushButton::clicked,this,[this]{showPage(5);});
        aLayout->addLayout(aHead);
        dashRecent=table({"Type","Book ID","Member ID","Date"});
        dashRecent->setMinimumHeight(258);
        dashRecent->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
        dashRecent->horizontalHeader()->setMinimumSectionSize(70);
        aLayout->addWidget(dashRecent);
        left->addWidget(activity,1);

        auto* actionPanel=new QFrame;
        actionPanel->setObjectName("quickActions");
        actionPanel->setStyleSheet("QFrame#quickActions{background:#ffffff;border:1px solid #dce6f4;border-radius:14px;}");
        auto* qLayout=new QVBoxLayout(actionPanel);
        qLayout->setContentsMargins(17,14,17,15);
        auto* qt=new QLabel("Quick Actions");
        qt->setStyleSheet("font-size:16px;font-weight:750;color:#192b48;background:transparent;");
        qLayout->addWidget(qt);
        auto* quick=new QHBoxLayout;
        quick->setSpacing(9);
        const QStringList actions={"+ Add Book","↗ Issue Book","↩ Return Book","◉ Members"};
        const QList<int> pages={1,3,4,2};
        for(int i=0;i<actions.size();++i){
            auto* b=btn(actions[i]);
            b->setStyleSheet(i==0?"background:#2563eb;color:white;border-radius:9px;padding:11px;font-size:12px;font-weight:650;":"background:#edf3fc;color:#24436b;border-radius:9px;padding:11px;font-size:12px;font-weight:650;");
            quick->addWidget(b,1);
            connect(b,&QPushButton::clicked,this,[this,pages,i]{showPage(pages[i]);});
        }
        qLayout->addLayout(quick);
        left->addWidget(actionPanel);

        auto* availabilityPanel=new QFrame;
        availabilityPanel->setObjectName("availabilityPanel");
        availabilityPanel->setStyleSheet("QFrame#availabilityPanel{background:#ffffff;border:1px solid #dce6f4;border-radius:14px;}");
        auto* avLayout=new QVBoxLayout(availabilityPanel);
        avLayout->setContentsMargins(18,17,18,18);
        avLayout->setSpacing(11);
        auto* avTitle=new QLabel("Inventory Health");
        avTitle->setStyleSheet("font-size:16px;font-weight:750;color:#192b48;background:transparent;");
        avLayout->addWidget(avTitle);
        auto* sub=new QLabel("Share of copies currently available");
        sub->setStyleSheet("color:#718199;font-size:11px;background:transparent;");
        sub->setWordWrap(true);
        avLayout->addWidget(sub);
        dashAvailabilityText=new QLabel("0%");
        dashAvailabilityText->setStyleSheet("font-size:29px;font-weight:800;color:#059669;background:transparent;");
        avLayout->addWidget(dashAvailabilityText);
        dashAvailability=new QProgressBar;
        dashAvailability->setRange(0,100);
        dashAvailability->setTextVisible(false);
        dashAvailability->setFixedHeight(11);
        dashAvailability->setStyleSheet("QProgressBar{background:#e5edf5;border:none;border-radius:5px;}QProgressBar::chunk{background:#10b981;border-radius:5px;}");
        avLayout->addWidget(dashAvailability);
        auto* info=new QFrame;
        info->setStyleSheet("background:#f4f8fd;border-radius:10px;");
        auto* infoLayout=new QVBoxLayout(info);
        infoLayout->setContentsMargins(13,12,13,12);
        dashMemberCount=new QLabel;
        dashStaffCount=new QLabel;
        dashTransactions=new QLabel;
        for(auto* label:{dashMemberCount,dashStaffCount,dashTransactions}){
            label->setStyleSheet("color:#40536e;font-size:12px;background:transparent;");
            infoLayout->addWidget(label);
        }
        avLayout->addWidget(info);
        right->addWidget(availabilityPanel);

        auto* dsPanel=new QFrame;
        dsPanel->setObjectName("dsPanel");
        dsPanel->setStyleSheet("QFrame#dsPanel{background:#edf4ff;border:1px solid #d6e6fb;border-radius:14px;}");
        auto* dsLayout=new QVBoxLayout(dsPanel);
        dsLayout->setContentsMargins(18,15,18,15);
        dsLayout->setSpacing(9);
        auto* dsTitle=new QLabel("Data Structures Engine");
        dsTitle->setStyleSheet("font-size:15px;font-weight:750;color:#1d3d72;background:transparent;");
        dsLayout->addWidget(dsTitle);
        for(const QString& line:{"→  Singly Linked List  ·  Books & loans","⇄  Doubly Linked List  ·  History","⟳  Circular Linked List  ·  Staff"}){
            auto* l=new QLabel(line);
            l->setStyleSheet("font-size:11px;color:#355783;background:transparent;");
            l->setWordWrap(true);
            dsLayout->addWidget(l);
        }
        right->addWidget(dsPanel);
        right->addStretch();
        lower->addLayout(left,7);
        lower->addLayout(right,4);
        v->addLayout(lower,1);
        // Allow lower panels to be reached without clipping, regardless of DPI.
        v->addStretch(0);
    }



// ===== refreshOverview =====
// refreshOverview — Qt GUI function. Included inside MainWindow in main.cpp.
    void refreshOverview(){int total=0,available=0;for(const auto& b:db.books.all()){total+=b.total;available+=b.available;}int issued=total-available;
        if(dashTitles)dashTitles->setText(QString::number(db.books.size()));
        if(dashCopies)dashCopies->setText(QString::number(total));
        if(dashAvailable)dashAvailable->setText(QString::number(available));
        if(dashIssued)dashIssued->setText(QString::number(issued));
        if(dashMemberCount)dashMemberCount->setText(QString("●  Registered Members     %1").arg(db.students.size()));
        if(dashStaffCount)dashStaffCount->setText(QString("●  Library Staff                  %1").arg(db.staff.size()));
        if(dashTransactions)dashTransactions->setText(QString("●  Total Transactions        %1").arg(db.history.size()));
        int percent=total?available*100/total:0;
        if(dashAvailability)dashAvailability->setValue(percent);
        if(dashAvailabilityText)dashAvailabilityText->setText(QString("%1% available").arg(percent));
        if(dashRecent){
            dashRecent->setRowCount(0);
            auto history=db.history.all();
            int from=std::max(0,static_cast<int>(history.size())-5);
            for(int i=static_cast<int>(history.size())-1;i>=from;--i){
                const auto& t=history[i];
                setRow(dashRecent,dashRecent->rowCount(),{qs(t.action),QString::number(t.bookId),QString::number(t.studentId),qs(t.date)});
            }
        }
        auto* next=db.staff.upcoming();rotationInfo->setText(next?QString("<b>Next librarian:</b> %1 (ID %2) &nbsp; | &nbsp; <b>Shift:</b> %3<br><br><b>Rotation size:</b> %4 — click to assign and advance").arg(qs(next->name)).arg(next->id).arg(qs(next->shift)).arg(db.staff.size()):"No librarians available — add staff to start rotation.");
        if(details){QString out=QString("<h3>Inventory Summary</h3><p>Titles: %1 &nbsp; | &nbsp; Total copies: %2 &nbsp; | &nbsp; Available: %3 &nbsp; | &nbsp; Issued: %4</p><h3>Book availability</h3>").arg(db.books.size()).arg(total).arg(available).arg(issued);for(const auto& b:db.books.all())out+=QString("<p>• %1 — %2 / %3 copies available</p>").arg(qs(b.title).toHtmlEscaped()).arg(b.available).arg(b.total);out+=QString("<h3>Activity</h3><p>Members: %1 &nbsp; | &nbsp; Active loans: %2 &nbsp; | &nbsp; History records: %3 &nbsp; | &nbsp; Staff: %4 &nbsp; | &nbsp; Waiting: %5</p>").arg(db.students.size()).arg(db.loans.size()).arg(db.history.size()).arg(db.staff.size()).arg(db.reservations.size());details->setText(out);}}



// ===== makeReports =====
// makeReports — Qt GUI function. Included inside MainWindow in main.cpp.
    void makeReports(){QVBoxLayout* v;stack->addWidget(page(&v));v->addWidget(heading("Reports & Analytics","Live counts, inventory status and CSV export"));auto* exportB=btn("Export Books to CSV");v->addWidget(exportB,0,Qt::AlignLeft);auto* report=new QLabel;report->setObjectName("metric");report->setWordWrap(true);report->setMinimumHeight(290);details=report;v->addWidget(report);v->addStretch();connect(exportB,&QPushButton::clicked,this,[this]{QString name=QFileDialog::getSaveFileName(this,"Export books","library_books.csv","CSV (*.csv)");if(name.isEmpty())return;QFile f(name);if(!f.open(QIODevice::WriteOnly|QIODevice::Text))return message("Unable to write file",false);QTextStream out(&f);out<<"ID,Title,Author,Category,Total,Available\n";auto escape=[](QString x){x.replace('"',"\"\"");return "\""+x+"\"";};for(const auto& b:db.books.all())out<<b.id<<","<<escape(qs(b.title))<<","<<escape(qs(b.author))<<","<<escape(qs(b.category))<<","<<b.total<<","<<b.available<<"\n";f.close();message("CSV exported");});}

