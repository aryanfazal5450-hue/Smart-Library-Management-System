from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle, PageBreak
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib import colors
from reportlab.lib.enums import TA_CENTER
from reportlab.lib.pagesizes import A4
from reportlab.lib.units import cm
from pathlib import Path
P=Path(__file__).parent/'Project_Report.pdf'
doc=SimpleDocTemplate(str(P),pagesize=A4,rightMargin=1.9*cm,leftMargin=1.9*cm,topMargin=1.5*cm,bottomMargin=1.5*cm)
s=getSampleStyleSheet();s.add(ParagraphStyle(name='TitleBlue',parent=s['Title'],textColor=colors.HexColor('#17365d'),fontSize=20,leading=25,spaceAfter=20));s.add(ParagraphStyle(name='SectionBlue',parent=s['Heading2'],textColor=colors.HexColor('#2156a5'),spaceBefore=12,spaceAfter=7));s.add(ParagraphStyle(name='TextCustom',parent=s['BodyText'],fontSize=10,leading=15,spaceAfter=7))
parts=[]
def p(t):parts.append(Paragraph(t,s['TextCustom']))
def h(t):parts.append(Paragraph(t,s['SectionBlue']))
parts.append(Paragraph('Smart Library Management System',s['TitleBlue']))
p('<b>Course:</b> Data Structures &nbsp;&nbsp; <b>Technology:</b> C++17 + Qt 6 Widgets &nbsp;&nbsp; <b>Project type:</b> Desktop GUI')
p('<b>Group members:</b> ________________________________________________')
h('1. Problem Statement')
p('A college library needs to maintain books, members, issuing, returning, and staff duty allocation. Manual record keeping is slow and error-prone. This project provides an interactive desktop application using custom-linked C++ node structures for all required data structure components.')
h('2. Data Structures and Exact Usage')
data=[['Data structure','Where used','Operations'],['Singly Linked List','Book inventory, members, active loans','Add, search, update, delete, traverse'],['Doubly Linked List','Issue/return transaction history','Append, prev/next, traversal'],['Circular Linked List','Librarian roster and duty rotation','Add, update, delete, next duty']]
t=Table(data,colWidths=[3.6*cm,5.7*cm,6.8*cm],repeatRows=1,hAlign='LEFT');t.setStyle(TableStyle([('BACKGROUND',(0,0),(-1,0),colors.HexColor('#214e86')),('TEXTCOLOR',(0,0),(-1,0),colors.white),('GRID',(0,0),(-1,-1),.5,colors.HexColor('#d7e0ed')),('ROWBACKGROUNDS',(0,1),(-1,-1),[colors.white,colors.HexColor('#f1f5fa')]),('VALIGN',(0,0),(-1,-1),'TOP'),('FONTSIZE',(0,0),(-1,-1),8.5),('BOTTOMPADDING',(0,0),(-1,-1),9),('TOPPADDING',(0,0),(-1,-1),9)]));parts.append(t)
h('3. Core GUI Functionality')
p('The nine GUI pages are Dashboard, Books, Members, Issue Book, Return Book, History, Staff, Duty Rotation, and Reports. Books and members include forms for CRUD and search. Issue and return update inventory in real time. History allows Previous/Next navigation and Reports can export book records to CSV.')
h('4. How GUI Connects with Data Structures')
p('A Qt push button emits a click signal. A C++ handler validates input and invokes a handwritten linked-list method such as books.add(), books.remove(), history.previous(), or staff.nextTurn(). The screen refreshes after changes. Qt controls show the records but do not replace the linked-list storage.')
h('5. Testing and Validation')
p('Backend C++ automated tests passed for adding/deleting nodes, duplicate ID prevention, issuing and returning, stock updates, doubly linked history traversal, and circular staff rotation. The app also validates empty fields, positive IDs, missing records, duplicate loans, and deletion of books/members with active loans. Full Qt GUI compile and Windows run still require verification on a machine with Qt 6 installed.')
h('6. Technical Decisions')
p('The GUI is implemented in Qt 6 Widgets using C++17. All required linked lists use manually allocated nodes and next/prev pointers. JSON stores snapshots between sessions; upon loading, records are reinserted into manual linked lists. No SQL database and no Python packages are required.')
h('7. Demonstration and Viva')
p('Start with sample data, show the Book CRUD workflow, issue and return a book, navigate transaction history, and assign staff repeatedly to show wrap-around. Source files include CMakeLists.txt, src/structures.hpp, and src/main.cpp. A separate VIVA_GUIDE.md contains short English and Roman Urdu explanations.')
doc.build(parts)
print(P)
