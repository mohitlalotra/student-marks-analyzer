#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

const int MAX_STUDENTS = 100;

struct Subject {
    string name;
    int mark;
};

struct Student {
    string name;
    vector<Subject> subjects;
};

class StudentMarksAnalyzer {
private:
    Student students[MAX_STUDENTS];
    int studentCount = 0;

    void bubbleSort(vector<Subject>& subjects, bool ascending) {
        int n = subjects.size();
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                if (ascending ? subjects[j].mark > subjects[j+1].mark : subjects[j].mark < subjects[j+1].mark) {
                    swap(subjects[j], subjects[j+1]);
                }
            }
        }
    }

    void saveStudentToFile(const Student& student) {
        ofstream file("student_records.txt", ios::app); // Append mode
        if (!file) {
            cout << "Error opening file for writing.\n";
            return;
        }

        file << "Student: " << student.name << "\n";
        for (const auto& subject : student.subjects) {
            file << "  Subject: " << subject.name << ", Mark: " << subject.mark << "\n";
        }
        file << "-------------------------\n";
        file.close();
        cout << "Student data saved to file successfully.\n";
    }

public:
    void addStudentWithSubjects(const string& studentName) {
        if (studentCount >= MAX_STUDENTS) {
            cout << "Maximum student limit reached.\n";
            return;
        }

        Student& student = students[studentCount];
        student.name = studentName;

        while (true) {
            string subjectName;
            int mark;

            cout << "Enter subject name (or 0 to stop): ";
            getline(cin, subjectName);
            if (subjectName == "0") break;

            cout << "Enter mark for " << subjectName << ": ";
            cin >> mark;
            cin.ignore(); // clear newline

            student.subjects.push_back({subjectName, mark});
        }

        studentCount++;
        saveStudentToFile(student); // Save after adding
    }

    void displayAllRecords() {
        if (studentCount == 0) {
            cout << "No records to display.\n";
            return;
        }

        for (int i = 0; i < studentCount; i++) {
            cout << "\nStudent " << i + 1 << ": " << students[i].name << "\n";
            for (const auto& sub : students[i].subjects) {
                cout << "  Subject: " << sub.name << ", Mark: " << sub.mark << "\n";
            }
        }
    }

    void calculateAverageMarks() {
        for (int i = 0; i < studentCount; i++) {
            int total = 0;
            for (const auto& sub : students[i].subjects) {
                total += sub.mark;
            }
            double avg = students[i].subjects.empty() ? 0 : (double)total / students[i].subjects.size();
            cout << students[i].name << "'s Average Marks: " << avg << "\n";
        }
    }

    void findMaximumMarks() {
        for (int i = 0; i < studentCount; i++) {
            if (students[i].subjects.empty()) {
                cout << students[i].name << " has no subjects.\n";
                continue;
            }
            int maxMark = students[i].subjects[0].mark;
            string maxSubject = students[i].subjects[0].name;
            for (const auto& sub : students[i].subjects) {
                if (sub.mark > maxMark) {
                    maxMark = sub.mark;
                    maxSubject = sub.name;
                }
            }
            cout << students[i].name << "'s Highest Mark: " << maxMark << " in " << maxSubject << "\n";
        }
    }

    void findMinimumMarks() {
        for (int i = 0; i < studentCount; i++) {
            if (students[i].subjects.empty()) {
                cout << students[i].name << " has no subjects.\n";
                continue;
            }
            int minMark = students[i].subjects[0].mark;
            string minSubject = students[i].subjects[0].name;
            for (const auto& sub : students[i].subjects) {
                if (sub.mark < minMark) {
                    minMark = sub.mark;
                    minSubject = sub.name;
                }
            }
            cout << students[i].name << "'s Lowest Mark: " << minMark << " in " << minSubject << "\n";
        }
    }

    void sortMarksForStudent(const string& studentName, bool ascending) {
        for (int i = 0; i < studentCount; i++) {
            if (students[i].name == studentName) {
                bubbleSort(students[i].subjects, ascending);
                cout << "Subjects for " << studentName << " sorted in " << (ascending ? "ascending" : "descending") << " order.\n";
                for (const auto& sub : students[i].subjects) {
                    cout << "  Subject: " << sub.name << ", Mark: " << sub.mark << "\n";
                }
                return;
            }
        }
        cout << "Student not found.\n";
    }

    void searchStudent(const string& studentName) {
        for (int i = 0; i < studentCount; i++) {
            if (students[i].name == studentName) {
                cout << "Student Found: " << studentName << "\n";
                for (const auto& sub : students[i].subjects) {
                    cout << "  Subject: " << sub.name << ", Mark: " << sub.mark << "\n";
                }
                return;
            }
        }
        cout << "Student not found.\n";
    }
};

int main() {
    StudentMarksAnalyzer analyzer;
    int choice;
    string studentName;

    while (true) {
        cout << "\nMenu:\n";
        cout << "1. Add Student and Subjects\n";
        cout << "2. Display All Records\n";
        cout << "3. Calculate Average Marks\n";
        cout << "4. Find Maximum Marks\n";
        cout << "5. Find Minimum Marks\n";
        cout << "6. Sort a Student's Marks (Ascending)\n";
        cout << "7. Sort a Student's Marks (Descending)\n";
        cout << "8. Search for a Student's Marks\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Enter student name (or 0 to cancel): ";
                getline(cin, studentName);
                if (studentName == "0") break;
                analyzer.addStudentWithSubjects(studentName);
                break;
            case 2:
                analyzer.displayAllRecords();
                break;
            case 3:
                analyzer.calculateAverageMarks();
                break;
            case 4:
                analyzer.findMaximumMarks();
                break;
            case 5:
                analyzer.findMinimumMarks();
                break;
            case 6:
                cout << "Enter student name to sort marks ascending: ";
                getline(cin, studentName);
                analyzer.sortMarksForStudent(studentName, true);
                break;
            case 7:
                cout << "Enter student name to sort marks descending: ";
                getline(cin, studentName);
                analyzer.sortMarksForStudent(studentName, false);
                break;
            case 8:
                cout << "Enter student name to search: ";
                getline(cin, studentName);
                analyzer.searchStudent(studentName);
                break;
            case 9:
                cout << "Exiting program.\n";
                return 0;
            default:
                cout << "Invalid choice.\n";
        }
    }

    return 0;
}
