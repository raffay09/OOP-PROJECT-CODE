#include <iostream>
#include <string>
#include <fstream>
using namespace std;

#define MAX_STUDENTS 50
#define MAX_COURSES 30

class student {
protected:
    string rollNumber;
    string name;
    string department;
    string program;

public:
    virtual void addStudent() = 0;
    virtual void displayStudent() = 0;
    virtual void updateStudent() = 0;
    virtual void calculateGpa() = 0;

    virtual string getRollNo() = 0;
    virtual string getName() = 0;
    virtual string getProgram() = 0;
    virtual float getGpa() = 0;

    virtual ~student() {}
};

class undergraduate : public student {
private:
    float gpa;

public:
    undergraduate() { gpa = 0.0; }

    void addStudent() override {
        cout << "Enter Name: "; 
        getline(cin, name);
        cout << "Enter Roll Number: "; 
        getline(cin, rollNumber);
        cout << "Enter Department: "; 
        getline(cin, department);
        cout << "Enter Program: "; 
        getline(cin, program);
    }

    void calculateGpa() override {
        cout << "Enter GPA: ";
        cin >> gpa;
        cin.ignore();
    }

    void displayStudent() override {
        cout << "\n--- UNDERGRADUATE STUDENT ---\n";
        cout << "Name: " << name << endl;
        cout << "Roll No: " << rollNumber << endl;
        cout << "Department: " << department << endl;
        cout << "Program: " << program << endl;
        cout << "GPA: " << gpa << endl;
    }

    void updateStudent() override {
        cout << "Enter New Name: "; 
        getline(cin, name);
        cout << "Enter New Department: "; 
        getline(cin, department);
        cout << "Enter New Program: "; 
        getline(cin, program);
    }

    string getRollNo() override { 
        return rollNumber;
     }
    string getName() override { 
        return name;
     }
    string getProgram() override { 
        return program;
     }
    float getGpa() override { 
        return gpa;
     }
};


class graduate : public student {
private:
    float gpa;
    string thesisTitle;

public:
    graduate() { gpa = 0.0; }

    void addStudent() override {
        cout << "Enter Name: "; 
        getline(cin, name);
        cout << "Enter Roll Number: "; 
        getline(cin, rollNumber);
        cout << "Enter Department: "; 
        getline(cin, department);
        cout << "Enter Program: "; 
        getline(cin, program);
        cout << "Enter Thesis Title: "; 
        getline(cin, thesisTitle);
    }

    void calculateGpa() override {
        cout << "Enter GPA: ";
        cin >> gpa;
        cin.ignore();
    }

    void displayStudent() override {
        cout << "\n--- GRADUATE STUDENT ---\n";
        cout << "Name: " << name << endl;
        cout << "Roll No: " << rollNumber << endl;
        cout << "Department: " << department << endl;
        cout << "Program: " << program << endl;
        cout << "Thesis: " << thesisTitle << endl;
        cout << "GPA: " << gpa << endl;
    }

    void updateStudent() override {
        cout << "Enter New Name: "; 
        getline(cin, name);
        cout << "Enter New Department: "; 
        getline(cin, department);
        cout << "Enter New Program: "; 
        getline(cin, program);
        cout << "Enter New Thesis Title: "; 
        getline(cin, thesisTitle);
    }

    string getRollNo() override { 
    return rollNumber; 
}
    string getName() override { 
        return name;
     }
    string getProgram() override { 
        return program;
     }
    float getGpa() override { 
        return gpa;
     }
};

class StudentManager {
private:
    student* students[MAX_STUDENTS];
    int count;

public:
    StudentManager() { count = 0; }

    void addStudent(student* s) {
        if (count < MAX_STUDENTS) {
            students[count++] = s;
            cout << "Student Added Successfully\n";
        }
    }

    int getCount() { return count; }

    student* getStudent(int index) {
        return students[index];
    }

    void displayAllStudents() {
        for (int i = 0; i < count; i++) {
            students[i]->displayStudent();
            cout << "---------------------\n";
        }
    }
};

class AnalyticsManager {
public:
    void calculateSubjectAverages(StudentManager &sm) {
        float sum = 0;
        for (int i = 0; i < sm.getCount(); i++)
            sum += sm.getStudent(i)->getGpa();

        if (sm.getCount() > 0)
            cout << "Average GPA: " << sum / sm.getCount() << endl;
        else
            cout << "No students available\n";
    }

    void generateGPADistribution(StudentManager &sm) {
        int high = 0, low = 0;
        for (int i = 0; i < sm.getCount(); i++) {
            if (sm.getStudent(i)->getGpa() >= 3.0)
                high++;
            else
                low++;
        }
        cout << "High GPA Students: " << high << endl;
        cout << "Low GPA Students: " << low << endl;
    }

    void findTopPerformers(StudentManager &sm) {
        if (sm.getCount() == 0) 
        return;

        student* top = sm.getStudent(0);
        for (int i = 1; i < sm.getCount(); i++)
            if (sm.getStudent(i)->getGpa() > top->getGpa())
                top = sm.getStudent(i);

        cout << "Top Student: " << top->getName()
             << " | GPA: " << top->getGpa() << endl;
    }

    void findBottomPerformers(StudentManager &sm) {
        if (sm.getCount() == 0) return;

        student* low = sm.getStudent(0);
        for (int i = 1; i < sm.getCount(); i++)
            if (sm.getStudent(i)->getGpa() < low->getGpa())
                low = sm.getStudent(i);

        cout << "Bottom Student: " << low->getName()
             << " | GPA: " << low->getGpa() << endl;
    }

    void calculatePassFailRatio(StudentManager &sm) {
        int pass = 0, fail = 0;
        for (int i = 0; i < sm.getCount(); i++) {
            if (sm.getStudent(i)->getGpa() >= 2.0)
                pass++;
            else
                fail++;
        }
        cout << "Pass: " << pass << " | Fail: " << fail << endl;
    }

    void generateSummaryReport(StudentManager &sm) {
        cout << "\n--- ANALYTICS SUMMARY REPORT ---\n";
        calculateSubjectAverages(sm);
        generateGPADistribution(sm);
        findTopPerformers(sm);
        findBottomPerformers(sm);
        calculatePassFailRatio(sm);
    }
};

class Course {
private:
    string courseCode;
    string courseName;
    int creditHours;
    string facultyName;

public:
    void addCourse() {
        cout << "Enter Course Code: "; 
        getline(cin, courseCode);
        cout << "Enter Course Name: "; 
        getline(cin, courseName);
        cout << "Enter Credit Hours: "; 
        cin >> creditHours; cin.ignore();
    }

    void displayCourse() {
        cout << "\n--- COURSE DETAILS ---\n";
        cout << "Course Code: " << courseCode << endl;
        cout << "Course Name: " << courseName << endl;
        cout << "Credit Hours: " << creditHours << endl;
        if (!facultyName.empty())
            cout << "Faculty: " << facultyName << endl;
    }

    void updateCourse() {
        cout << "Enter New Course Name: "; 
        
        getline(cin, courseName);
        cout << "Enter New Credit Hours: ";
         cin >> creditHours; cin.ignore();
    }

    void assignFaculty() {
        cout << "Enter Faculty Name: ";
         getline(cin, facultyName);
    }

    string getCourseCode() {
         return courseCode;
         }
    string getCourseName() {
         return courseName;
         }
    int getCreditHours() {
         return creditHours; 
        }
};

class CourseManager {
private:
    Course courses[MAX_COURSES];
    int count;

public:
    CourseManager() {
        count = 0;
    }

    void addCourse() {
        if (count < MAX_COURSES) {
            courses[count++].addCourse();
            cout << "Course Added Successfully\n";
        } else {
            cout << "Course Limit Reached\n";
        }
    }

    void displayAllCourses() {
        for (int i = 0; i < count; i++) {
            courses[i].displayCourse();
            cout << "------------------\n";
        }
    }

    Course* searchCourseByCode(string code) {
        for (int i = 0; i < count; i++) {
            if (courses[i].getCourseCode() == code)
                return &courses[i];
        }
        return nullptr;
    }

    void updateCourse(string code) {
        Course* c = searchCourseByCode(code);
        if (c)
            c->updateCourse();
        else
            cout << "Course Not Found \n";
    }

    void assignFacultyToCourse(string code) {
        Course* c = searchCourseByCode(code);
        if (c)
            c->assignFaculty();
        else
            cout << "Course Not Found\n";
    }

    void saveCoursesToFile() {
        ofstream file("courses.txt");
        for (int i = 0; i < count; i++) {
            file << courses[i].getCourseCode() << ","
                 << courses[i].getCourseName() << ","
                 << courses[i].getCreditHours() << endl;
        }
        file.close();
        cout << "Courses Saved to File \n";
    }

    void loadCoursesFromFile() {
        cout << "Loading courses from file (basic demo)...\n";
    }
};

void displayMainMenu() {
    cout << "\n======= UNIVERSITY MANAGEMENT SYSTEM =======\n";
    cout << "1. Student Management\n";
    cout << "2. Course Management\n";
    cout << "3. Attendance Management\n";
    cout << "4. Analytics Dashboard\n";
    cout << "5. Exit\n";
    cout << "===========================================\n";
    cout << "Enter your choice: ";
}

void displayStudentMenu() {
    cout << "\n======= STUDENT MANAGEMENT =======\n";
    cout << "1. Add Undergraduate Student\n";
    cout << "2. Add Graduate Student\n";
    cout << "3. Display All Students\n";
    cout << "4. Calculate GPA for Student\n";
    cout << "5. Update Student Details\n";
    cout << "6. Back to Main Menu\n";
    cout << "==================================\n";
    cout << "Enter your choice: ";
}

void displayCourseMenu() {
    cout << "\n======= COURSE MANAGEMENT =======\n";
    cout << "1. Add Course\n";
    cout << "2. Display All Courses\n";
    cout << "3. Update Course\n";
    cout << "4. Assign Faculty to Course\n";
    cout << "5. Save Courses to File\n";
    cout << "6. Back to Main Menu\n";
    cout << "=================================\n";
    cout << "Enter your choice: ";
}

void displayAttendanceMenu() {
    cout << "\n======= ATTENDANCE MANAGEMENT =======\n";
    cout << "1. Mark Attendance\n";
    cout << "2. View Student Attendance\n";
    cout << "3. View Course Attendance\n";
    cout << "4. Generate Attendance Report\n";
    cout << "5. Save Attendance to File\n";
    cout << "6. Back to Main Menu\n";
    cout << "====================================\n";
    cout << "Enter your choice: ";
}

void displayAnalyticsMenu() {
    cout << "\n======= ANALYTICS DASHBOARD =======\n";
    cout << "1. Calculate Average GPA\n";
    cout << "2. Generate GPA Distribution\n";
    cout << "3. Find Top Performers\n";
    cout << "4. Find Bottom Performers\n";
    cout << "5. Calculate Pass/Fail Ratio\n";
    cout << "6. Generate Full Summary Report\n";
    cout << "7. Back to Main Menu\n";
    cout << "===================================\n";
    cout << "Enter your choice: ";
}

#define MAX_ATTENDANCE 100



class Attendance {
private:
    string rollNo;
    string courseCode;
    int presentDays;
    int totalDays;

public:
    void setAttendance(string roll, string course) {
        rollNo = roll;
        courseCode = course;
        presentDays = 0;
        totalDays = 0;
    }

    void markPresent() {
        presentDays++;
        totalDays++;
        cout << "Marked Present\n";
    }

    void markAbsent() {
        totalDays++;
        cout << "Marked Absent\n";
    }

    float getPercentage() {
        if (totalDays == 0) return 0.0;
        return (presentDays * 100.0) / totalDays;
    }

    void display() {
        cout << "Roll: " << rollNo << " | Course: " << courseCode
             << " | Present: " << presentDays << "/" << totalDays
             << " | Percentage: " << getPercentage() << "%\n";
    }

    string getRollNo() { return rollNo; }
    string getCourseCode() { return courseCode; }
};

// ATTENDANCE MANAGER
class AttendanceManager {
private:
    Attendance records[MAX_ATTENDANCE];
    int count;

public:
    AttendanceManager() {
        count = 0;
    }

    void markAttendance() {
        if (count >= MAX_ATTENDANCE) {
            cout << "Attendance record limit reached!\n";
            return;
        }

        string roll, course;
        char choice;
        
        cout << "Enter Student Roll Number: ";
        getline(cin, roll);
        cout << "Enter Course Code: ";
        getline(cin, course);
        
        records[count].setAttendance(roll, course);
        
        cout << "Mark as (P)resent or (A)bsent? ";
        cin >> choice;
        cin.ignore();
        
        if (choice == 'P' || choice == 'p') {
            records[count].markPresent();
        } else {
            records[count].markAbsent();
        }
        
        count++;
    }

    void viewStudentAttendance(string rollNo) {
        cout << "\nAttendance for Student: " << rollNo << "\n";
        cout << "-------------------------\n";
        
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (records[i].getRollNo() == rollNo) {
                records[i].display();
                found = true;
            }
        }
        if (!found) {
            cout << "No attendance records found for this student.\n";
        }
    }

    void viewCourseAttendance(string courseCode) {
        cout << "\nAttendance for Course: " << courseCode << "\n";
        cout << "-------------------------\n";
        
        bool found = false;
        for (int i = 0; i < count; i++) {
            if (records[i].getCourseCode() == courseCode) {
                records[i].display();
                found = true;
            }
        }
        if (!found) {
            cout << "No attendance records found for this course.\n";
        }
    }

    void generateAttendanceReport() { 
        cout << "\n=== ATTENDANCE SUMMARY REPORT ===\n";
        cout << "Total Attendance Records: " << count << "\n";
        cout << "-----------------------------\n";
        
        for (int i = 0; i < count; i++) {
            records[i].display();
        }
    }

    void saveAttendanceToFile() {
        ofstream file("attendance.txt");
        for (int i = 0; i < count; i++) {
            file << records[i].getRollNo() << ","
                 << records[i].getCourseCode() << ","
                 << records[i].getPercentage() << endl;
        }
        file.close();
        cout << "Attendance saved to file!\n";
    }
};

// MAIN FUNCTION
int main() {
    StudentManager sm;
    CourseManager cm;
    AttendanceManager am;
    AnalyticsManager anm;
    
    int choice, subChoice;
    string input;
    
    do {

        cout << "\n======= UNIVERSITY MANAGEMENT SYSTEM =======\n";
        cout << "1. Student Management\n";
        cout << "2. Course Management\n";
        cout << "3. Attendance Management\n";
        cout << "4. Analytics Dashboard\n";
        cout << "5. Exit\n";
        cout << "===========================================\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();
        
        switch(choice) {
            case 1: 
                do {
                    cout << "\n======= STUDENT MANAGEMENT =======\n";
                    cout << "1. Add Undergraduate Student\n";
                    cout << "2. Add Graduate Student\n";
                    cout << "3. Display All Students\n";
                    cout << "4. Back to Main Menu\n";
                    cout << "==================================\n";
                    cout << "Enter your choice: ";
                    cin >> subChoice;
                    cin.ignore();
                    
                    switch(subChoice) {
                        case 1: {
                            undergraduate* ug = new undergraduate();
                            ug->addStudent();
                            ug->calculateGpa();
                            sm.addStudent(ug);
                            break;
                        }
                        case 2: {
                            graduate* g = new graduate();
                            g->addStudent();
                            g->calculateGpa();
                            sm.addStudent(g);
                            break;
                        }
                        case 3:
                            sm.displayAllStudents();
                            break;
                    }
                } while(subChoice != 4);
                break;
                
            case 2: // Course Management
                do {
                    cout << "\n======= COURSE MANAGEMENT =======\n";
                    cout << "1. Add Course\n";
                    cout << "2. Display All Courses\n";
                    cout << "3. Back to Main Menu\n";
                    cout << "=================================\n";
                    cout << "Enter your choice: ";
                    cin >> subChoice;
                    cin.ignore();
                    
                    switch(subChoice) {
                        case 1:
                            cm.addCourse();
                            break;
                        case 2:
                            cm.displayAllCourses();
                            break;
                    }
                } while(subChoice != 3);
                break;
                
            case 3:
                do {
                    cout << "\n======= ATTENDANCE MANAGEMENT =======\n";
                    cout << "1. Mark Attendance\n";
                    cout << "2. View Student Attendance\n";
                    cout << "3. View Course Attendance\n";
                    cout << "4. Generate Attendance Report\n";
                    cout << "5. Save Attendance to File\n";
                    cout << "6. Back to Main Menu\n";
                    cout << "====================================\n";
                    cout << "Enter your choice: ";
                    cin >> subChoice;
                    cin.ignore();
                    
                    switch(subChoice) {
                        case 1:
                            am.markAttendance();
                            break;
                        case 2:
                            cout << "Enter Student Roll Number: ";
                            getline(cin, input);
                            am.viewStudentAttendance(input);
                            break;
                        case 3:
                            cout << "Enter Course Code: ";
                            getline(cin, input);
                            am.viewCourseAttendance(input);
                            break;
                        case 4:
                            am.generateAttendanceReport();  
                            break;
                        case 5:
                            am.saveAttendanceToFile();  
                            break;
                    }
                } while(subChoice != 6);
                break;
                
            case 4: 
                do {
                    cout << "\n======= ANALYTICS DASHBOARD =======\n";
                    cout << "1. Calculate Average GPA\n";
                    cout << "2. Generate GPA Distribution\n";
                    cout << "3. Find Top Performers\n";
                    cout << "4. Find Bottom Performers\n";
                    cout << "5. Calculate Pass/Fail Ratio\n";
                    cout << "6. Generate Full Summary Report\n";
                    cout << "7. Back to Main Menu\n";
                    cout << "===================================\n";
                    cout << "Enter your choice: ";
                    cin >> subChoice;
                    cin.ignore();
                    
                    switch(subChoice) {
                        case 1:
                            anm.calculateSubjectAverages(sm);
                            break;
                        case 2:
                            anm.generateGPADistribution(sm);
                            break;
                        case 3:
                            anm.findTopPerformers(sm);
                            break;
                        case 4:
                            anm.findBottomPerformers(sm);
                            break;
                        case 5:
                            anm.calculatePassFailRatio(sm);
                            break;
                        case 6:
                            anm.generateSummaryReport(sm);
                            break;
                    }
                } while(subChoice != 7);
                break;
                
            case 5:
                cout << "Exiting... Goodbye!\n";
                break;
                
            default:
                cout << "Invalid choice! Please try again.\n";
        }
        
    } while(choice != 5);
    
    return 0;
}