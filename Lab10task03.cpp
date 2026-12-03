#include <iostream>
#include <string>
using namespace std;

// MODEL
class Gradebook {
private:
    string course;
    string names[10];
    int marks[10];
    int count;

public:
    Gradebook(string c) {
        course=c;
        count=0;
    }

    bool addStudent(string name,int mark) {
        if(count>=10 || mark<0 || mark>100) {
            return false;
        }

        names[count]=name;
        marks[count]=mark;
        count++;

        return true;
    }

    string getCourse() const {
        return course;
    }

    int getCount() const {
        return count;
    }

    string getName(int i) const {
        return names[i];
    }

    int getMarks(int i) const {
        return marks[i];
    }

    double average() const {
        if(count==0) {
            return 0;
        }

        int sum=0;

        for(int i=0;i<count;i++) {
            sum+=marks[i];
        }

        return (double)sum/count;
    }

    int topIndex() const {
        if(count==0) {
            return -1;
        }

        int top=0;

        for(int i=1;i<count;i++) {
            if(marks[i]>marks[top]) {
                top=i;
            }
        }

        return top;
    }
};

// VIEW
class ReportView {
public:
    virtual void showReport(const Gradebook& book)=0;

    virtual ~ReportView() {}
};

// VIEW
class TableView:public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout<<"--- "<<book.getCourse()<<" (table) ---"<<endl;

        for(int i=0;i<book.getCount();i++) {
            cout<<"  "<<book.getName(i)
                <<" : "<<book.getMarks(i)<<endl;
        }
    }
};

// VIEW
class ChartView:public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout<<"--- "<<book.getCourse()
            <<" (chart, * = 10 marks) ---"<<endl;

        for(int i=0;i<book.getCount();i++) {
            cout<<"  "<<book.getName(i)<<" : ";

            for(int j=0;j<book.getMarks(i)/10;j++) {
                cout<<"*";
            }

            cout<<endl;
        }
    }
};

// VIEW
class SummaryView:public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout<<"--- "<<book.getCourse()<<" (summary) ---"<<endl;

        cout<<" Students: "<<book.getCount()<<endl;
        cout<<" Average : "<<book.average()<<endl;

        int top=book.topIndex();

        if(top!=-1) {
            cout<<"  Top      : "<<book.getName(top)<<endl;
        } else {
            cout<<"  Top      : None"<<endl;
        }
    }
};

// VIEW - EXTRA
class GradeView:public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout<<"--- "<<book.getCourse()<<" (grades) ---"<<endl;

        for(int i=0;i<book.getCount();i++) {
            int mark=book.getMarks(i);
            char grade;

            if(mark>=85) {
                grade='A';
            } else if(mark>=70) {
                grade='B';
            } else if(mark>=50) {
                grade='C';
            } else {
                grade='F';
            }

            cout<<"  "<<book.getName(i)<<" : "<<grade<<endl;
        }
    }
};

// CONTROLLER
class ReportController {
private:
    Gradebook& model;
    ReportView* view;

public:
    ReportController(Gradebook& book):model(book) {
        view=nullptr;
    }

    void setView(ReportView* v) {
        view=v;
    }

    void show() {
        if(view==nullptr) {
            cout<<"No view selected"<<endl;
        } else {
            view->showReport(model);
        }
    }
};

int main() {
    Gradebook book("OOP");

    book.addStudent("Ali",78);
    book.addStudent("Sara",91);
    book.addStudent("Omar",55);
    book.addStudent("Hina",66);

    TableView table;
    ChartView chart;
    SummaryView summary;
    GradeView grade;

    ReportController controller(book);
    controller.show();
    ReportView* views[4]={
        &table,&chart,&summary,&grade
    };

    for(int i=0;i<4;i++) {
        controller.setView(views[i]);
        controller.show();
    }

    return 0;
}
