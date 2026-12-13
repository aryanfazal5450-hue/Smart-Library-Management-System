#include "structures.hpp"
#include <QtWidgets>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QDate>
#include <algorithm>
#include <functional>
#include <QProgressBar>
#include <QGraphicsDropShadowEffect>

static QString qs(const std::string& s){return QString::fromStdString(s);}
static std::string ss(const QString& s){return s.trimmed().toStdString();}
static QLabel* heading(const QString& title,const QString& sub){auto* label=new QLabel("<span style='font-size:25px;font-weight:750'>"+title+"</span><br><span style='color:#64748b'>"+sub+"</span>");label->setTextFormat(Qt::RichText);return label;}
static QPushButton* btn(const QString& text){auto* b=new QPushButton(text);b->setMinimumHeight(37);b->setCursor(Qt::PointingHandCursor);return b;}
static QTableWidget* table(const QStringList& cols){auto* t=new QTableWidget(0,cols.size());t->setHorizontalHeaderLabels(cols);t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);t->verticalHeader()->hide();t->setAlternatingRowColors(true);t->setSelectionBehavior(QAbstractItemView::SelectRows);t->setSelectionMode(QAbstractItemView::SingleSelection);t->setEditTriggers(QAbstractItemView::NoEditTriggers);t->setMinimumHeight(290);return t;}
static void setRow(QTableWidget* t,int r,const QStringList& values){t->insertRow(r);for(int i=0;i<values.size();++i)t->setItem(r,i,new QTableWidgetItem(values[i]));}
static int selectedId(QTableWidget* t){int row=t->currentRow();return row<0?-1:t->item(row,0)->text().toInt();}
static QWidget* page(QVBoxLayout** output){auto* w=new QWidget;auto* v=new QVBoxLayout(w);v->setContentsMargins(25,20,25,20);v->setSpacing(14);*output=v;return w;}
static QWidget* fieldDialog(QWidget* parent,const QString& title,const QStringList& fields,QStringList& result,const QStringList& defaults={}){
    QDialog d(parent);d.setWindowTitle(title);d.resize(440,110+fields.size()*60);auto* layout=new QVBoxLayout(&d);auto* form=new QFormLayout;QList<QLineEdit*> edits;
    for(int i=0;i<fields.size();++i){auto* e=new QLineEdit(i<defaults.size()?defaults[i]:QString());e->setPlaceholderText(fields[i]);form->addRow(fields[i]+":",e);edits.append(e);}layout->addLayout(form);
    auto* actions=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);QObject::connect(actions,&QDialogButtonBox::accepted,&d,&QDialog::accept);QObject::connect(actions,&QDialogButtonBox::rejected,&d,&QDialog::reject);layout->addWidget(actions);
    if(d.exec()!=QDialog::Accepted)return nullptr;result.clear();for(auto* e:edits)result<<e->text().trimmed();return parent;
}
static bool validId(const QString& s,int& val){bool ok=false;val=s.toInt(&ok);return ok&&val>0;}

class MainWindow:public QMainWindow{
    Library db;
    QStackedWidget* stack=nullptr;
    QLabel *metrics=nullptr,*status=nullptr,*details=nullptr,*historyCurrent=nullptr,*rotationInfo=nullptr;
    QLabel *dashTitles=nullptr,*dashCopies=nullptr,*dashAvailable=nullptr,*dashIssued=nullptr;
    QLabel *dashMemberCount=nullptr,*dashStaffCount=nullptr,*dashTransactions=nullptr,*dashAvailabilityText=nullptr;
    QProgressBar *dashAvailability=nullptr;
    QTableWidget *dashRecent=nullptr;
    QTableWidget *booksTable=nullptr,*studentsTable=nullptr,*loansTable=nullptr,*historyTable=nullptr,*staffTable=nullptr,*assignmentTable=nullptr,*reservationsTable=nullptr;
    QLineEdit *bookSearch=nullptr,*studentSearch=nullptr,*historySearch=nullptr,*staffSearch=nullptr;
    QComboBox *issueBook=nullptr,*issueMember=nullptr,*rotationBook=nullptr,*rotationMember=nullptr,*reserveBook=nullptr,*reserveMember=nullptr;
    QVBoxLayout *reportContent=nullptr;
    QList<QPushButton*> nav;
    QString storage;
    const QStringList names={"Dashboard","Books","Members","Issue Book","Return Book","History","Staff","Duty Rotation","Reservations","Reports"};
public:
    MainWindow(){
        setWindowTitle("LibraFlow | Smart Library Management System");resize(1270,785);setMinimumSize(1020,620);
        storage=QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);QDir().mkpath(storage);storage+="/library_data.json";
        buildUi();bool firstRun=!QFile::exists(storage);load();if(firstRun)seed();refresh();
        statusBar()->showMessage("Ready • All core records use manually linked C++ nodes");
    }
    ~MainWindow()override{save();}
private:
    #include "gui/01_Navigation_Dashboard.inc"
    #include "gui/02_Books_Members.inc"
    #include "gui/03_Issue_Return_History.inc"
    #include "gui/04_Staff_Queue_Data.inc"

};
int main(int argc,char** argv){QApplication app(argc,argv);app.setApplicationName("LibraFlow Smart Library");app.setOrganizationName("DS Project");MainWindow window;window.show();return app.exec();}
