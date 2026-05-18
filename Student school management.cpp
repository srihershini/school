#include <iostream>
#include <fstream>
using namespace std;

class Student {
public:
    int roll;
    string name;
    float marks;

    void input() {
        cout << "Enter Roll Number: ";
        cin >> roll;
        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Marks: ";
        cin >> marks;
    }

    void display() {
        cout << "\nRoll: " << roll
             << "\nName: " << name
             << "\nMarks: " << marks << endl;
    }
};

// ✅ Check if roll already exists
bool exists(int roll) {
    Student s;
    ifstream file("students.txt");

    if (!file) return false;

    while (file >> s.roll) {
        file.ignore();
        getline(file, s.name);
        file >> s.marks;
        file.ignore();

        if (s.roll == roll)
            return true;
    }
    return false;
}

// ➤ Add Student
void addStudent() {
    Student s;
    s.input();

    if (exists(s.roll)) {
        cout << "Roll number already exists!\n";
        return;
    }

    ofstream file("students.txt", ios::app);
    if (!file) {
        cout << "Error opening file!\n";
        return;
    }

    file << s.roll << "\n"
         << s.name << "\n"
         << s.marks << "\n";

    file.close();
    cout << "Record saved successfully!\n";
}

// ➤ Display Students
void displayStudents() {
    Student s;
    ifstream file("students.txt");

    if (!file) {
        cout << "No data found!\n";
        return;
    }

    while (file >> s.roll) {
        file.ignore();
        getline(file, s.name);
        file >> s.marks;
        file.ignore();

        s.display();
        cout << "----------------------\n";
    }

    file.close();
}

// ➤ Search Student
void searchStudent() {
    int roll;
    bool found = false;
    Student s;
    ifstream file("students.txt");

    if (!file) {
        cout << "File not found!\n";
        return;
    }

    cout << "Enter Roll Number to search: ";
    cin >> roll;

    while (file >> s.roll) {
        file.ignore();
        getline(file, s.name);
        file >> s.marks;
        file.ignore();

        if (s.roll == roll) {
            s.display();
            found = true;
        }
    }

    if (!found)
        cout << "Student not found!\n";

    file.close();
}

// ➤ Delete Student
void deleteStudent() {
    int roll;
    bool found = false;
    Student s;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    if (!file || !temp) {
        cout << "Error opening file!\n";
        return;
    }

    cout << "Enter Roll Number to delete: ";
    cin >> roll;

    while (file >> s.roll) {
        file.ignore();
        getline(file, s.name);
        file >> s.marks;
        file.ignore();

        if (s.roll != roll) {
            temp << s.roll << "\n"
                 << s.name << "\n"
                 << s.marks << "\n";
        } else {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "Record deleted successfully!\n";
    else
        cout << "Student not found!\n";
}

// ➤ Update Student
void updateStudent() {
    int roll;
    bool found = false;
    Student s;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    if (!file || !temp) {
        cout << "Error opening file!\n";
        return;
    }

    cout << "Enter Roll Number to update: ";
    cin >> roll;

    while (file >> s.roll) {
        file.ignore();
        getline(file, s.name);
        file >> s.marks;
        file.ignore();

        if (s.roll == roll) {
            cout << "Enter new details:\n";
            s.input();
            found = true;
        }

        temp << s.roll << "\n"
             << s.name << "\n"
             << s.marks << "\n";
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "Record updated successfully!\n";
    else
        cout << "Student not found!\n";
}

// ➤ Main Menu
int main() {
    int choice;

    do {
        cout << "\n===== Student Management System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
