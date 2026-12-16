#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdio>
using namespace std;

struct Student
{
    int roll;
    string name;
    string department;
    int year;
};


void addStudent()
{
    Student s;

    ofstream file("students.txt", ios::app);

    cout << "\nEnter Roll Number: ";
    cin >> s.roll;

    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, s.name);

    cout << "Enter Department: ";
    getline(cin, s.department);

    cout << "Enter Year: ";
    cin >> s.year;

    file << s.roll << "|" << s.name << "|"
         << s.department << "|" << s.year << endl;

    file.close();

    cout << "\nStudent Added Successfully!\n";
}


void displayStudents()
{
    ifstream file("students.txt");
    string line;
    Student s;
    bool found = false;

    cout << "\n--- Student Details ---\n";

    while (getline(file, line))
    {
        stringstream ss(line);
        string roll;

        getline(ss, roll, '|');
        getline(ss, s.name, '|');
        getline(ss, s.department, '|');

        string year;
        getline(ss, year, '|');

        s.roll = stoi(roll);
        s.year = stoi(year);

        cout << "\nRoll Number: " << s.roll;
        cout << "\nName: " << s.name;
        cout << "\nDepartment: " << s.department;
        cout << "\nYear: " << s.year << endl;

        found = true;
    }

    if (!found)
        cout << "No student records found!\n";

    file.close();
}


void updateStudent()
{
    int roll;
    bool found = false;
    string line;

    cout << "\nEnter Roll Number to Update: ";
    cin >> roll;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    while (getline(file, line))
    {
        stringstream ss(line);
        string r, name, dept, year;

        getline(ss, r, '|');
        getline(ss, name, '|');
        getline(ss, dept, '|');
        getline(ss, year, '|');

        if (stoi(r) == roll)
        {
            found = true;

            cout << "Enter New Name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter New Department: ";
            getline(cin, dept);

            cout << "Enter New Year: ";
            getline(cin, year);
        }

        temp << r << "|" << name << "|"
             << dept << "|" << year << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "\nStudent Updated Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}


void deleteStudent()
{
    int roll;
    bool found = false;
    string line;

    cout << "\nEnter Roll Number to Delete: ";
    cin >> roll;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    while (getline(file, line))
    {
        stringstream ss(line);
        string r, name, dept, year;

        getline(ss, r, '|');

        if (stoi(r) == roll)
        {
            found = true;
            continue;
        }

        temp << line << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "\nStudent Deleted Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====";
        cout << "\n1. Add Student";
        cout << "\n2. Update Student";
        cout << "\n3. Delete Student";
        cout << "\n4. Display Students";
        cout << "\n5. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                updateStudent();
                break;

            case 3:
                deleteStudent();
                break;

            case 4:
                displayStudents();
                break;

            case 5:
                cout << "\nThank You!";
                break;

            default:
                cout << "\nInvalid Choice!";
        }

    } while (choice != 5);

    return 0;
}