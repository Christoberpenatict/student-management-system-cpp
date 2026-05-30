#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

struct Student {
    int rollNumber;
    string name;
    string course;
    float gpa;
};

void addStudent();
void displayAllStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void clearInputBuffer();

const string FILE_NAME = "students.txt";

int main() {
    int choice;

    while (true) {
        cout << "\n=========================================\n";
        cout << "       STUDENT MANAGEMENT SYSTEM         \n";
        cout << "=========================================\n";
        cout << "1. Add New Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student by Roll Number\n";
        cout << "4. Update Student Record\n";
        cout << "5. Delete Student Record\n";
        cout << "6. Exit\n";
        cout << "=========================================\n";
        cout << "Enter your choice (1-6): ";
        
        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number.\n";
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6:
                cout << "\nExiting system. Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice! Please select between 1 and 6.\n";
        }
    }
    return 0;
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void addStudent() {
    ofstream outFile(FILE_NAME, ios::app);
    if (!outFile) {
        cout << "Error opening file for writing!\n";
        return;
    }

    Student s;
    cout << "\n--- Add New Student ---\n";
    cout << "Enter Roll Number: ";
    while (!(cin >> s.rollNumber)) {
        cout << "Invalid input. Enter a valid integer for Roll Number: ";
        clearInputBuffer();
    }
    
    clearInputBuffer(); 
    cout << "Enter Full Name: ";
    getline(cin, s.name);
    cout << "Enter Course: ";
    getline(cin, s.course);
    cout << "Enter GPA (0.0 - 10.0): ";
    while (!(cin >> s.gpa) || s.gpa < 0.0 || s.gpa > 10.0) {
        cout << "Invalid GPA. Enter a value between 0.0 and 10.0: ";
        clearInputBuffer();
    }

    outFile << s.rollNumber << "|" << s.name << "|" << s.course << "|" << s.gpa << "\n";
    outFile.close();

    cout << "\nRecord added successfully!\n";
}

void displayAllStudents() {
    ifstream inFile(FILE_NAME);
    if (!inFile) {
        cout << "\nNo records found. Please add a student first.\n";
        return;
    }

    string rollStr, name, course, gpaStr;
    
    cout << "\n-----------------------------------------------------------------\n";
    cout << left << setw(10) << "Roll No" << setw(25) << "Name" << setw(20) << "Course" << setw(8) << "GPA" << endl;
    cout << "-----------------------------------------------------------------\n";

    bool hasRecords = false;
    while (getline(inFile, rollStr, '|') && 
           getline(inFile, name, '|') && 
           getline(inFile, course, '|') && 
           getline(inFile, gpaStr)) {
        
        hasRecords = true;
        cout << left << setw(10) << rollStr 
             << setw(25) << name 
             << setw(20) << course 
             << setw(8) << gpaStr << endl;
    }

    if (!hasRecords) {
        cout << "No student records available.\n";
    }
    cout << "-----------------------------------------------------------------\n";
    inFile.close();
}

void searchStudent() {
    ifstream inFile(FILE_NAME);
    if (!inFile) {
        cout << "\nNo records found.\n";
        return;
    }

    int targetRoll;
    cout << "\nEnter Roll Number to search: ";
    cin >> targetRoll;

    string rollStr, name, course, gpaStr;
    bool found = false;

    while (getline(inFile, rollStr, '|') && 
           getline(inFile, name, '|') && 
           getline(inFile, course, '|') && 
           getline(inFile, gpaStr)) {
        
        if (stoi(rollStr) == targetRoll) {
            found = true;
            cout << "\n--- Student Found ---\n";
            cout << "Roll Number : " << rollStr << endl;
            cout << "Name        : " << name << endl;
            cout << "Course      : " << course << endl;
            cout << "GPA         : " << gpaStr << endl;
            break;
        }
    }

    if (!found) {
        cout << "\nStudent with Roll Number " << targetRoll << " not found.\n";
    }
    inFile.close();
}

void updateStudent() {
    ifstream inFile(FILE_NAME);
    if (!inFile) {
        cout << "\nNo records found to update.\n";
        return;
    }

    int targetRoll;
    cout << "\nEnter Roll Number to update: ";
    cin >> targetRoll;

    ofstream tempFile("temp.txt");
    string rollStr, name, course, gpaStr;
    bool found = false;

    while (getline(inFile, rollStr, '|') && 
           getline(inFile, name, '|') && 
           getline(inFile, course, '|') && 
           getline(inFile, gpaStr)) {
        
        if (stoi(rollStr) == targetRoll) {
            found = true;
            Student updated;
            updated.rollNumber = targetRoll; 
            
            cout << "\nRecord Found! Enter New Details:\n";
            clearInputBuffer();
            
            cout << "Enter New Name: ";
            getline(cin, updated.name);
            cout << "Enter New Course: ";
            getline(cin, updated.course);
            cout << "Enter New GPA (0.0 - 10.0): ";
            while (!(cin >> updated.gpa) || updated.gpa < 0.0 || updated.gpa > 10.0) {
                cout << "Invalid GPA. Enter a value between 0.0 and 10.0: ";
                clearInputBuffer();
            }

            tempFile << updated.rollNumber << "|" << updated.name << "|" << updated.course << "|" << updated.gpa << "\n";
        } else {
            tempFile << rollStr << "|" << name << "|" << course << "|" << gpaStr << "\n";
        }
    }

    inFile.close();
    tempFile.close();

    remove(FILE_NAME.c_str());
    rename("temp.txt", FILE_NAME.c_str());

    if (found) {
        cout << "\nRecord updated successfully!\n";
    } else {
        cout << "\nStudent with Roll Number " << targetRoll << " not found.\n";
    }
}

void deleteStudent() {
    ifstream inFile(FILE_NAME);
    if (!inFile) {
        cout << "\nNo records found to delete.\n";
        return;
    }

    int targetRoll;
    cout << "\nEnter Roll Number to delete: ";
    cin >> targetRoll;

    ofstream tempFile("temp.txt");
    string rollStr, name, course, gpaStr;
    bool found = false;

    while (getline(inFile, rollStr, '|') && 
           getline(inFile, name, '|') && 
           getline(inFile, course, '|') && 
           getline(inFile, gpaStr)) {
        
        if (stoi(rollStr) == targetRoll) {
            found = true; 
        } else {
            tempFile << rollStr << "|" << name << "|" << course << "|" << gpaStr << "\n";
        }
    }

    inFile.close();
    tempFile.close();

    remove(FILE_NAME.c_str());
    rename("temp.txt", FILE_NAME.c_str());

    if (found) {
        cout << "\nRecord deleted successfully!\n";
    } else {
        cout << "\nStudent with Roll Number " << targetRoll << " not found.\n";
    }
}
