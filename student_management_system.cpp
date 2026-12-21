#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <limits>

using namespace std;

// Student Class
class Student {
public:
    string name;
    string roll_no;
    string course;
    string email_id;
    string contact_no;
    string address;
};

// Student Management System Class
class StudentManagementSystem {
private:
    vector<Student> students;
    string filename = "studentRecord.txt";

    // Load records from file
    void loadRecords() {
        students.clear();

        ifstream file(filename);
        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            Student s;

            if (getline(ss, s.name, '|') &&
                getline(ss, s.roll_no, '|') &&
                getline(ss, s.course, '|') &&
                getline(ss, s.email_id, '|') &&
                getline(ss, s.contact_no, '|') &&
                getline(ss, s.address)) {

                students.push_back(s);
            }
        }

        file.close();
    }

    // Save records into file
    void saveRecords() {
        ofstream file(filename);

        if (!file) {
            cout << "\nError saving records!\n";
            return;
        }

        for (const Student &s : students) {
            file << s.name << "|"
                 << s.roll_no << "|"
                 << s.course << "|"
                 << s.email_id << "|"
                 << s.contact_no << "|"
                 << s.address << "\n";
        }

        file.close();
    }

    // Get non-empty input
    string getInput(string message) {
        string value;

        while (true) {
            cout << message;
            getline(cin, value);

            if (value.empty() || value.find('|') != string::npos) {
                cout << "Invalid input! Try again.\n";
            } else {
                return value;
            }
        }
    }

    // Find student using roll number
    int findStudent(string roll) {
        for (int i = 0; i < students.size(); i++) {
            if (students[i].roll_no == roll) {
                return i;
            }
        }

        return -1;
    }

    // Display one student
    void displayStudent(const Student &s) {
        cout << "\n-----------------------------------\n";
        cout << "Student Name : " << s.name << endl;
        cout << "Roll Number  : " << s.roll_no << endl;
        cout << "Course       : " << s.course << endl;
        cout << "Email ID     : " << s.email_id << endl;
        cout << "Contact No   : " << s.contact_no << endl;
        cout << "Address      : " << s.address << endl;
        cout << "-----------------------------------\n";
    }

public:

    // Constructor
    StudentManagementSystem() {
        loadRecords();
    }

    // 1. Insert Student
    void insertStudent() {
        Student s;

        cout << "\n========== ADD STUDENT ==========\n";

        s.name = getInput("Enter Name: ");
        s.roll_no = getInput("Enter Roll Number: ");

        if (findStudent(s.roll_no) != -1) {
            cout << "\nRoll number already exists!\n";
            return;
        }

        s.course = getInput("Enter Course: ");
        s.email_id = getInput("Enter Email ID: ");
        s.contact_no = getInput("Enter Contact Number: ");
        s.address = getInput("Enter Address: ");

        students.push_back(s);
        saveRecords();

        cout << "\nStudent Record Added Successfully!\n";
    }

    // 2. Display All Students
    void displayRecords() {
        cout << "\n========== STUDENT RECORDS ==========\n";

        if (students.empty()) {
            cout << "\nNo Student Records Found!\n";
            return;
        }

        for (const Student &s : students) {
            displayStudent(s);
        }

        cout << "\nTotal Students: " << students.size() << endl;
    }

    // 3. Modify Student
    void modifyStudent() {
        cout << "\n========== MODIFY STUDENT ==========\n";

        string roll = getInput("Enter Roll Number to Modify: ");

        int index = findStudent(roll);

        if (index == -1) {
            cout << "\nStudent Not Found!\n";
            return;
        }

        cout << "\nCurrent Student Details:";
        displayStudent(students[index]);

        cout << "\nEnter Updated Details:\n";

        students[index].name = getInput("Enter New Name: ");
        students[index].course = getInput("Enter New Course: ");
        students[index].email_id = getInput("Enter New Email ID: ");
        students[index].contact_no = getInput("Enter New Contact: ");
        students[index].address = getInput("Enter New Address: ");

        saveRecords();

        cout << "\nStudent Record Updated Successfully!\n";
    }

    // 4. Search Student
    void searchStudent() {
        cout << "\n========== SEARCH STUDENT ==========\n";

        string roll = getInput("Enter Roll Number: ");

        int index = findStudent(roll);

        if (index == -1) {
            cout << "\nStudent Not Found!\n";
        } else {
            cout << "\nStudent Found!\n";
            displayStudent(students[index]);
        }
    }

    // 5. Delete Student
    void deleteStudent() {
        cout << "\n========== DELETE STUDENT ==========\n";

        string roll = getInput("Enter Roll Number to Delete: ");

        int index = findStudent(roll);

        if (index == -1) {
            cout << "\nStudent Not Found!\n";
            return;
        }

        displayStudent(students[index]);

        string confirm = getInput("Are you sure? (Y/N): ");

        if (confirm == "Y" || confirm == "y") {
            students.erase(students.begin() + index);

            saveRecords();

            cout << "\nStudent Deleted Successfully!\n";
        } else {
            cout << "\nDelete Operation Cancelled!\n";
        }
    }

    // Main Menu
    void menu() {
        int choice;

        do {
            cout << "\n\n";
            cout << "====================================\n";
            cout << "      STUDENT MANAGEMENT SYSTEM     \n";
            cout << "====================================\n";

            cout << "1. Add New Student\n";
            cout << "2. Display All Students\n";
            cout << "3. Modify Student\n";
            cout << "4. Search Student\n";
            cout << "5. Delete Student\n";
            cout << "6. Exit\n";

            cout << "====================================\n";
            cout << "Enter Your Choice: ";

            string input;
            getline(cin, input);

            stringstream ss(input);

            if (!(ss >> choice) || (ss >> ws && !ss.eof())) {
                choice = 0;
            }

            switch (choice) {
                case 1:
                    insertStudent();
                    break;

                case 2:
                    displayRecords();
                    break;

                case 3:
                    modifyStudent();
                    break;

                case 4:
                    searchStudent();
                    break;

                case 5:
                    deleteStudent();
                    break;

                case 6:
                    cout << "\nThank You for Using Student Management System!\n";
                    break;

                default:
                    cout << "\nInvalid Choice! Please Try Again.\n";
            }

        } while (choice != 6);
    }
};

// Main Function
int main() {
    StudentManagementSystem sms;

    sms.menu();

    return 0;
}