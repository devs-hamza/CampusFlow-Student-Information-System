#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

struct student
{
    string name;
    string nid;
    string gender;
    string program;
    string dob;
    string id;
    string phone;
    int level = 0;
    double gpa = 0.0;
};

student students[250];
int studentcount = 0;

struct enrollment
{
    string studentid;
    string coursecode;
};

enrollment enrollments[1000];
int enrollmentcount = 0;

bool studenthasenrollment(string id);
bool coursehasenrollment(string code);
void unenrollstudent();

void saveToFile(student* s)
{
    if (s == nullptr)
    {
        cerr << "Invalid student pointer.\n";
        return;
    }

    ofstream datafile("data_storage/students.txt", ios::app);
    if (!datafile)
    {
        cerr << "Error opening students.txt for writing.\n";
        return;
    }

    datafile << s->id << ','
             << s->name << ','
             << s->nid << ','
             << s->gender << ','
             << s->program << ','
             << s->dob << ','
             << s->phone << ','
             << s->level << '\n';
}

void loadFromFile(student s[], int& count)
{
    count = 0;
    ifstream datafile("data_storage/students.txt");

    if (!datafile)
        return;

    student temp;
    while (count < 250 && getline(datafile, temp.id, ','))
    {
        if (!getline(datafile, temp.name, ',') ||
            !getline(datafile, temp.nid, ',') ||
            !getline(datafile, temp.gender, ',') ||
            !getline(datafile, temp.program, ',') ||
            !getline(datafile, temp.dob, ',') ||
            !getline(datafile, temp.phone, ',') ||
            !(datafile >> temp.level))
        {
            break;
        }

        datafile.ignore(numeric_limits<streamsize>::max(), '\n');
        s[count] = temp;
        count++;
    }
}

void rewriteFile(student s[], int size)
{
    ofstream datafile("data_storage/students.txt");
    if (!datafile)
    {
        cerr << "Error opening students.txt for writing.\n";
        return;
    }

    for (int i = 0; i < size; i++)
    {
        datafile << s[i].id << ','
                 << s[i].name << ','
                 << s[i].nid << ','
                 << s[i].gender << ','
                 << s[i].program << ','
                 << s[i].dob << ','
                 << s[i].phone << ','
                 << s[i].level << '\n';
    }
}

bool studentexists(string id)
{
    for (int i = 0; i < studentcount; i++)
    {
        if (students[i].id == id)
            return true;
    }
    return false;
}

void IDvalid(string& id)
{
    if (id.length() > 2)
        id[2] = static_cast<char>(toupper(static_cast<unsigned char>(id[2])));
}

string uniid(int c)
{
    string idnum = to_string(c + 1);
    while (idnum.length() < 4)
        idnum = "0" + idnum;

    return "26P" + idnum;
}

void addstudent()
{
    if (studentcount >= 250)
    {
        cout << "Student storage is full.\n";
        return;
    }

    student info;
    string name;

    cout << "Enter student name (First then Last):\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    bool valid = false;
    while (!valid)
    {
        getline(cin, name);
        valid = !name.empty();

        int spaceCount = 0;
        for (int i = 0; i < static_cast<int>(name.length()); i++)
        {
            if (name[i] == ' ')
            {
                if (i == 0 || i == static_cast<int>(name.length()) - 1 ||
                    (i > 0 && name[i - 1] == ' '))
                    valid = false;
                else
                    spaceCount++;
            }
            else if (!isalpha(static_cast<unsigned char>(name[i])))
            {
                valid = false;
            }
        }

        if (spaceCount != 1)
            valid = false;

        if (!valid)
            cout << "Enter exactly two names using letters and one space:\n";
    }
    info.name = name;

    string natid;
    cout << "Enter student National ID (13 digits):\n";
    while (true)
    {
        cin >> natid;
        bool validNID = natid.length() == 13 && natid[0] == '3';

        for (int i = 0; i < static_cast<int>(natid.length()); i++)
        {
            if (!isdigit(static_cast<unsigned char>(natid[i])))
                validNID = false;
        }

        for (int i = 0; i < studentcount; i++)
        {
            if (students[i].nid == natid)
                validNID = false;
        }

        if (validNID)
            break;

        cout << "Invalid or duplicate National ID. Enter 13 digits again:\n";
    }
    info.nid = natid;

    string gender;
    cout << "Enter Gender (M/F): ";
    cin >> gender;
    while (gender != "F" && gender != "f" && gender != "M" && gender != "m")
    {
        cout << "Invalid answer. Enter M or F: ";
        cin >> gender;
    }
    info.gender = (gender == "F" || gender == "f") ? "Female" : "Male";

    int day, month, year;
    cout << "Enter date of birth (DD MM YYYY):\n";

    while (true)
    {
        if (!(cin >> day >> month >> year))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid date format. Enter DD MM YYYY:\n";
            continue;
        }

        bool validDate = true;
        bool leapYear = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
        int daysInMonth[] = {0, 31, leapYear ? 29 : 28, 31, 30, 31, 30,
                             31, 31, 30, 31, 30, 31};

        if (month < 1 || month > 12)
            validDate = false;
        else if (day < 1 || day > daysInMonth[month])
            validDate = false;

        if (year < 1900 || year > 2009)
            validDate = false;

        if (validDate)
            break;

        cout << "Invalid date. Enter a valid date as DD MM YYYY:\n";
    }

    info.dob = to_string(day) + "/" + to_string(month) + "/" + to_string(year);

    cout << "Enter phone number: ";
    string phn;
    cin >> phn;
    while (phn.length() != 11 || phn[0] != '0' || phn[1] != '3' ||
           phn.find_first_not_of("0123456789") != string::npos)
    {
        cout << "Invalid phone number. Enter again: ";
        cin >> phn;
    }
    info.phone = phn;

    cout << "Select student's program:\n"
         << "1. BSCS\n2. BSIT\n3. BSAI\nEnter choice: ";
    int choice;
    while (!(cin >> choice) || choice < 1 || choice > 3)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter 1, 2, or 3: ";
    }

    if (choice == 1)
        info.program = "BSCS";
    else if (choice == 2)
        info.program = "BSIT";
    else
        info.program = "BSAI";

    cout << "Enter student's Academic level (1-4): ";
    while (!(cin >> info.level) || info.level < 1 || info.level > 4)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid level. Enter a number from 1 to 4: ";
    }

    int idNumber = studentcount;
    info.id = uniid(idNumber);
    while (studentexists(info.id))
    {
        idNumber++;
        info.id = uniid(idNumber);
    }

    // Dynamically allocate a student record and pass its address to saveToFile().
    student* ptr = new student(info);

    students[studentcount] = *ptr;
    saveToFile(ptr);

    // Release the dynamically allocated memory after saving the record.
    delete ptr;
    ptr = nullptr;

    studentcount++;

    cout << "\nStudent added successfully.\n";
    cout << "Student code is: " << info.id << '\n';
}

void searchbyid(string enteredid)
{
    IDvalid(enteredid);
    bool found = false;

    for (int i = 0; i < studentcount; i++)
    {
        if (students[i].id == enteredid)
        {
            cout << "Student ID: " << students[i].id << '\n'
                 << "Name: " << students[i].name << '\n'
                 << "National ID: " << students[i].nid << '\n'
                 << "Gender: " << students[i].gender << " | DOB: " << students[i].dob
                 << " | Phone: " << students[i].phone << '\n'
                 << "Program: " << students[i].program << " | Level: " << students[i].level << "\n\n";
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Student not found.\n";
}

void searchbynatid(string enterednatid)
{
    bool found = false;

    for (int i = 0; i < studentcount; i++)
    {
        if (students[i].nid == enterednatid)
        {
            cout << "Student ID: " << students[i].id << '\n'
                 << "Name: " << students[i].name << '\n'
                 << "National ID: " << students[i].nid << '\n'
                 << "Gender: " << students[i].gender << " | DOB: " << students[i].dob
                 << " | Phone: " << students[i].phone << '\n'
                 << "Program: " << students[i].program << " | Level: " << students[i].level << "\n\n";
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Student not found.\n";
}

void searchbyname(string searchname)
{
    bool found = false;

    for (int i = 0; i < studentcount; i++)
    {
        if (students[i].name == searchname)
        {
            cout << "Student ID: " << students[i].id << '\n'
                 << "Name: " << students[i].name << '\n'
                 << "National ID: " << students[i].nid << '\n'
                 << "Gender: " << students[i].gender << " | DOB: " << students[i].dob
                 << " | Phone: " << students[i].phone << '\n'
                 << "Program: " << students[i].program << " | Level: " << students[i].level << "\n\n";
            found = true;
        }
    }

    if (!found)
        cout << "Student not found.\n";
}

void updatestudent(student students[], int& size, string searchid)
{
    loadFromFile(students, size);
    studentcount = size;

    cout << "Enter the student ID to update:\n";
    cin >> searchid;
    IDvalid(searchid);

    for (int i = 0; i < size; i++)
    {
        if (students[i].id == searchid)
        {
            cout << "WHICH FIELD DO YOU WANT TO UPDATE?\n"
                 << "1. Phone number\n2. Program\n3. Level\n4. Cancel\nEnter your choice: ";

            int choice;
            cin >> choice;

            switch (choice)
            {
            case 1:
            {
                string phone;
                cout << "Enter new phone number: ";
                cin >> phone;
                while (phone.length() != 11 || phone[0] != '0' || phone[1] != '3' ||
                       phone.find_first_not_of("0123456789") != string::npos)
                {
                    cout << "Invalid phone. Enter again: ";
                    cin >> phone;
                }
                students[i].phone = phone;
                break;
            }
            case 2:
            {
                int programChoice;
                cout << "Select new program:\n"
                     << "1. BSCS\n2. BSIT\n3. BSAI\nEnter choice: ";
                while (!(cin >> programChoice) || programChoice < 1 || programChoice > 3)
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid choice. Enter 1, 2, or 3: ";
                }

                if (programChoice == 1)
                    students[i].program = "BSCS";
                else if (programChoice == 2)
                    students[i].program = "BSIT";
                else
                    students[i].program = "BSAI";
                break;
            }
            case 3:
            {
                int level;
                cout << "Enter new level: ";
                while (!(cin >> level) || level < 1 || level > 4)
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid level. Enter again (1-4): ";
                }
                students[i].level = level;
                break;
            }
            case 4:
                cout << "Update cancelled.\n";
                return;
            default:
                cout << "Invalid choice. Update cancelled.\n";
                return;
            }

            rewriteFile(students, size);
            cout << "Student information updated successfully.\n";
            return;
        }
    }

    cout << "Student not found.\n";
}

bool deletestudent(student students[], int& size, string searchid)
{
    loadFromFile(students, size);
    studentcount = size;

    cout << "Enter the student ID to delete:\n";
    cin >> searchid;
    IDvalid(searchid);

    int index = -1;
    for (int i = 0; i < size; i++)
    {
        if (students[i].id == searchid)
        {
            index = i;
            cout << "Student ID: " << students[i].id << '\n'
                 << "Name: " << students[i].name << '\n'
                 << "National ID: " << students[i].nid << '\n'
                 << "Gender: " << students[i].gender << " | DOB: " << students[i].dob
                 << " | Phone: " << students[i].phone << '\n'
                 << "Program: " << students[i].program << " | Level: " << students[i].level << "\n\n";
            break;
        }
    }

    if (index == -1)
    {
        cout << "Student not found.\n";
        return false;
    }

    if (studenthasenrollment(searchid))
    {
        cout << "This student still has enrolled courses. Remove those enrollments first.\n";
        return false;
    }

    char confirmation;
    cout << "Are you sure you want to delete this student? (Y/N): ";
    cin >> confirmation;

    if (confirmation == 'Y' || confirmation == 'y')
    {
        for (int j = index; j < size - 1; j++)
            students[j] = students[j + 1];

        size--;
        studentcount = size;
        rewriteFile(students, size);
        cout << "Student deleted successfully.\n";
    }
    else
    {
        cout << "Delete operation is cancelled.\n";
    }

    return true;
}

void listalphabetically(student students[], int studentcount)
{
    if (studentcount == 0)
    {
        cout << "No students found.\n";
        return;
    }

    for (int i = 0; i < studentcount - 1; i++)
    {
        for (int j = 0; j < studentcount - i - 1; j++)
        {
            if (students[j].name > students[j + 1].name)
            {
                student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    cout << "No\tName\t\t\tID\n";
    for (int i = 0; i < studentcount; i++)
        cout << i + 1 << '\t' << students[i].name << "\t\t" << students[i].id << '\n';
}

void listById(student students[], int studentcount)
{
    if (studentcount == 0)
    {
        cout << "No students found.\n";
        return;
    }

    for (int i = 0; i < studentcount - 1; i++)
    {
        for (int j = 0; j < studentcount - i - 1; j++)
        {
            if (students[j].id > students[j + 1].id)
            {
                student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    cout << "No\tID\t\tName\n";
    for (int i = 0; i < studentcount; i++)
        cout << i + 1 << '\t' << students[i].id << "\t" << students[i].name << '\n';
}

////////////////////////////////////////////////////////

struct course
{
    string code;
    string title;
    int hours = 0;
};

course courses[200];
int coursecount = 0;

void saveFile(course C)
{
    ofstream data("data_storage/courses.txt", ios::app);
    if (!data)
    {
        cerr << "Error opening courses.txt for writing.\n";
        return;
    }

    data << C.code << '\n' << C.title << '\n' << C.hours << '\n';
}

void loadCoursesFromFile(course c[], int& count)
{
    count = 0;
    ifstream datafile("data_storage/courses.txt");
    if (!datafile)
        return;

    while (count < 200 && getline(datafile, c[count].code))
    {
        if (!getline(datafile, c[count].title) || !(datafile >> c[count].hours))
            break;

        datafile.ignore(numeric_limits<streamsize>::max(), '\n');
        count++;
    }
}

void rewritecourseFile(course courses[], int size)
{
    ofstream data("data_storage/courses.txt");
    if (!data)
    {
        cerr << "Error opening courses.txt for writing.\n";
        return;
    }

    for (int i = 0; i < size; i++)
        data << courses[i].code << '\n' << courses[i].title << '\n' << courses[i].hours << '\n';
}

bool courseexists(string code)
{
    for (int i = 0; i < coursecount; i++)
    {
        if (courses[i].code == code)
            return true;
    }
    return false;
}

string codee()
{
    string code;

    while (true)
    {
        cout << "Enter Course Code (3 letters followed by 3 digits):\n";
        cin >> code;

        if (code.length() != 6)
        {
            cout << "Code must be exactly 6 characters long.\n";
            continue;
        }

        bool valid = true;
        for (int i = 0; i < 3; i++)
        {
            if (!isalpha(static_cast<unsigned char>(code[i])))
                valid = false;
            code[i] = static_cast<char>(toupper(static_cast<unsigned char>(code[i])));
        }

        for (int i = 3; i < 6; i++)
        {
            if (!isdigit(static_cast<unsigned char>(code[i])))
                valid = false;
        }

        if (valid)
            return code;

        cout << "Invalid code. Use 3 letters followed by 3 digits.\n";
    }
}

void addcourse()
{
    if (coursecount >= 200)
    {
        cout << "Course storage is full.\n";
        return;
    }

    course cde;
    cde.code = codee();

    while (courseexists(cde.code))
    {
        cout << "Course code already exists. Enter another code.\n";
        cde.code = codee();
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Course Title:\n";
    getline(cin, cde.title);

    while (cde.title.empty())
    {
        cout << "Course title cannot be empty. Enter again:\n";
        getline(cin, cde.title);
    }

    bool duplicateTitle = true;
    while (duplicateTitle)
    {
        duplicateTitle = false;
        for (int i = 0; i < coursecount; i++)
        {
            if (courses[i].title == cde.title)
            {
                duplicateTitle = true;
                cout << "Course title already exists. Enter another title:\n";
                getline(cin, cde.title);
                break;
            }
        }
    }

    cout << "Enter Credit Hours (2-4):\n";
    while (!(cin >> cde.hours) || cde.hours < 2 || cde.hours > 4)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid credit hours. Enter 2, 3, or 4:\n";
    }

    courses[coursecount] = cde;
    saveFile(cde);
    coursecount++;

    cout << "Course added successfully.\n";
}

void viewcourse()
{
    loadCoursesFromFile(courses, coursecount);

    cout << "Viewing courses:\n";
    cout << "No.\tCode\tTitle\t\t\tCredit Hours\n";

    if (coursecount == 0)
    {
        cout << "No courses found.\n";
        return;
    }

    for (int i = 0; i < coursecount; i++)
        cout << i + 1 << ".\t" << courses[i].code << '\t'
             << courses[i].title << "\t\t" << courses[i].hours << '\n';
}

void updatecourse(course courses[], int& size)
{
    loadCoursesFromFile(courses, size);
    coursecount = size;

    string searchcode;
    cout << "Enter the course code to update:\n";
    cin >> searchcode;

    for (int i = 0; i < static_cast<int>(searchcode.length()); i++)
        searchcode[i] = static_cast<char>(toupper(static_cast<unsigned char>(searchcode[i])));

    for (int i = 0; i < size; i++)
    {
        if (courses[i].code == searchcode)
        {
            cout << "Course code: " << courses[i].code << '\n'
                 << "Course title: " << courses[i].title << '\n'
                 << "Course credit hours: " << courses[i].hours << '\n';

            cout << "WHICH FIELD DO YOU WANT TO UPDATE?\n"
                 << "1. Course code\n2. Course title\n3. Course credit hours\n4. Cancel\nEnter your choice: ";

            int choice;
            cin >> choice;

            switch (choice)
            {
            case 1:
            {
                if (coursehasenrollment(courses[i].code))
                {
                    cout << "Students are enrolled in this course. Its code cannot be changed.\n";
                    return;
                }

                string newCode = codee();
                while (newCode != courses[i].code && courseexists(newCode))
                {
                    cout << "Course code already exists. Enter another code.\n";
                    newCode = codee();
                }
                courses[i].code = newCode;
                break;
            }
            case 2:
            {
                cout << "Enter new course title:\n";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, courses[i].title);
                while (courses[i].title.empty())
                {
                    cout << "Course title cannot be empty. Enter again:\n";
                    getline(cin, courses[i].title);
                }
                for (int j = 0; j < size; j++)
                {
                    if (j != i && courses[j].title == courses[i].title)
                    {
                        cout << "Course title already exists. Enter another title:\n";
                        getline(cin, courses[i].title);
                        j = -1;
                    }
                }
                break;
            }
            case 3:
                cout << "Enter updated course credit hours (2-4): ";
                while (!(cin >> courses[i].hours) || courses[i].hours < 2 || courses[i].hours > 4)
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input. Enter 2, 3, or 4: ";
                }
                break;
            case 4:
                cout << "Update cancelled.\n";
                return;
            default:
                cout << "Invalid choice. Update cancelled.\n";
                return;
            }

            rewritecourseFile(courses, size);
            cout << "Course information updated successfully.\n";
            return;
        }
    }

    cout << "Course not found.\n";
}

bool deletecourse(course courses[], int& size)
{
    loadCoursesFromFile(courses, size);
    coursecount = size;

    cout << "Enter the course code to delete:\n";
    string searchcode;
    cin >> searchcode;

    for (int i = 0; i < static_cast<int>(searchcode.length()); i++)
        searchcode[i] = static_cast<char>(toupper(static_cast<unsigned char>(searchcode[i])));

    int index = -1;
    for (int i = 0; i < size; i++)
    {
        if (courses[i].code == searchcode)
        {
            index = i;
            cout << "Course code: " << courses[i].code << '\n'
                 << "Title: " << courses[i].title << '\n'
                 << "Credit Hours: " << courses[i].hours << '\n';
            break;
        }
    }

    if (index == -1)
    {
        cout << "Course not found.\n";
        return false;
    }

    if (coursehasenrollment(searchcode))
    {
        cout << "Students are enrolled in this course. You cannot delete it yet.\n";
        return false;
    }

    char confirmation;
    cout << "Are you sure you want to delete this course? (Y/N): ";
    cin >> confirmation;

    if (confirmation == 'Y' || confirmation == 'y')
    {
        for (int j = index; j < size - 1; j++)
            courses[j] = courses[j + 1];

        size--;
        coursecount = size;
        rewritecourseFile(courses, size);
        cout << "Course deleted successfully.\n";
    }
    else
    {
        cout << "Delete operation is cancelled.\n";
    }

    return true;
}

///////////////////////////////////////////////////////////////////////

void saveEnrollment(enrollment e)
{
    ofstream data("data_storage/enrollments.txt", ios::app);
    if (!data)
    {
        cerr << "Error opening enrollments.txt for writing.\n";
        return;
    }

    data << e.studentid << ',' << e.coursecode << '\n';
}

void loadEnrollmentsFromFile()
{
    enrollmentcount = 0;
    ifstream data("data_storage/enrollments.txt");
    if (!data)
        return;

    while (enrollmentcount < 1000 &&
           getline(data, enrollments[enrollmentcount].studentid, ','))
    {
        if (!getline(data, enrollments[enrollmentcount].coursecode))
            break;
        enrollmentcount++;
    }
}

void rewriteEnrollmentsFile()
{
    ofstream data("data_storage/enrollments.txt");
    if (!data)
    {
        cerr << "Error opening enrollments.txt for writing.\n";
        return;
    }

    for (int i = 0; i < enrollmentcount; i++)
        data << enrollments[i].studentid << ',' << enrollments[i].coursecode << '\n';
}

bool enrollmentexists(string id, string code)
{
    for (int i = 0; i < enrollmentcount; i++)
    {
        if (enrollments[i].studentid == id && enrollments[i].coursecode == code)
            return true;
    }
    return false;
}

bool studenthasenrollment(string id)
{
    loadEnrollmentsFromFile();
    for (int i = 0; i < enrollmentcount; i++)
    {
        if (enrollments[i].studentid == id)
            return true;
    }
    return false;
}

bool coursehasenrollment(string code)
{
    loadEnrollmentsFromFile();
    for (int i = 0; i < enrollmentcount; i++)
    {
        if (enrollments[i].coursecode == code)
            return true;
    }
    return false;
}

void enrollstudent()
{
    loadFromFile(students, studentcount);
    loadCoursesFromFile(courses, coursecount);
    loadEnrollmentsFromFile();

    if (studentcount == 0 || coursecount == 0)
    {
        cout << "Add at least one student and one course before enrollment.\n";
        return;
    }

    if (enrollmentcount >= 1000)
    {
        cout << "Enrollment storage is full.\n";
        return;
    }

    string id;
    cout << "Enter student ID: ";
    cin >> id;
    IDvalid(id);

    if (!studentexists(id))
    {
        cout << "Student not found.\n";
        return;
    }

    cout << "\nAvailable courses:\n";
    for (int i = 0; i < coursecount; i++)
        cout << courses[i].code << " - " << courses[i].title
             << " (" << courses[i].hours << " credit hours)\n";

    char more;
    do
    {
        string code;
        cout << "Enter course code to enroll: ";
        cin >> code;
        for (int i = 0; i < static_cast<int>(code.length()); i++)
            code[i] = static_cast<char>(toupper(static_cast<unsigned char>(code[i])));

        if (!courseexists(code))
        {
            cout << "Course not found. Choose a course from the list.\n";
        }
        else if (enrollmentexists(id, code))
        {
            cout << "Student is already enrolled in this course.\n";
        }
        else
        {
            enrollment e;
            e.studentid = id;
            e.coursecode = code;
            enrollments[enrollmentcount] = e;
            saveEnrollment(e);
            enrollmentcount++;
            cout << "Student enrolled successfully.\n";
        }

        if (enrollmentcount >= 1000)
        {
            cout << "Enrollment storage is full.\n";
            break;
        }

        cout << "Enroll this student in another course? (Y/N): ";
        cin >> more;
    } while (more == 'Y' || more == 'y');
}

void viewenrollments()
{
    loadFromFile(students, studentcount);
    loadCoursesFromFile(courses, coursecount);
    loadEnrollmentsFromFile();

    if (enrollmentcount == 0)
    {
        cout << "No course enrollments found.\n";
        return;
    }

    cout << "Student ID\tStudent Name\tCourse Code\tCourse Title\n";
    for (int i = 0; i < enrollmentcount; i++)
    {
        string studentname = "Unknown student";
        string coursetitle = "Unknown course";

        for (int j = 0; j < studentcount; j++)
        {
            if (students[j].id == enrollments[i].studentid)
            {
                studentname = students[j].name;
                break;
            }
        }

        for (int j = 0; j < coursecount; j++)
        {
            if (courses[j].code == enrollments[i].coursecode)
            {
                coursetitle = courses[j].title;
                break;
            }
        }

        cout << enrollments[i].studentid << "\t"
             << studentname << "\t"
             << enrollments[i].coursecode << "\t"
             << coursetitle << '\n';
    }
}

void em()
{
    cout << "\n                 COURSE ENROLLMENT MANAGEMENT\n";
    cout << "1. Enroll Student in Course\n2. View All Enrollments\n3. Remove Enrollment\n4. Back to Main Menu\nEnter your choice: ";
}

///////////////////////////////////////////////////////////////////////

struct grade
{
    string studentid;
    string coursecode;
    int midterm = 0;
    int final = 0;
    double weightedpoints = 0.0;
};

grade grades[500];
int gradecount = 0;

void savegradetofile(grade g)
{
    ofstream datafile("data_storage/grades.txt", ios::app);
    if (!datafile)
    {
        cerr << "Error opening grades.txt for writing.\n";
        return;
    }

    datafile << g.studentid << ','
             << g.coursecode << ','
             << g.midterm << ','
             << g.final << '\n';
}

void loadgradesfromfile(grade g[], int& count)
{
    count = 0;
    ifstream datafile("data_storage/grades.txt");
    if (!datafile)
        return;

    while (count < 500 && getline(datafile, g[count].studentid, ','))
    {
        if (!getline(datafile, g[count].coursecode, ',') ||
            !(datafile >> g[count].midterm))
            break;

        datafile.ignore();
        if (!(datafile >> g[count].final))
            break;

        datafile.ignore(numeric_limits<streamsize>::max(), '\n');
        count++;
    }
}

void unenrollstudent()
{
    loadEnrollmentsFromFile();
    loadgradesfromfile(grades, gradecount);

    string id, code;
    cout << "Enter student ID: ";
    cin >> id;
    IDvalid(id);
    cout << "Enter course code: ";
    cin >> code;
    for (int i = 0; i < static_cast<int>(code.length()); i++)
        code[i] = static_cast<char>(toupper(static_cast<unsigned char>(code[i])));

    int index = -1;
    for (int i = 0; i < enrollmentcount; i++)
    {
        if (enrollments[i].studentid == id && enrollments[i].coursecode == code)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        cout << "This student is not enrolled in that course.\n";
        return;
    }

    for (int i = 0; i < gradecount; i++)
    {
        if (grades[i].studentid == id && grades[i].coursecode == code)
        {
            cout << "A grade already exists for this course. Enrollment cannot be removed.\n";
            return;
        }
    }

    for (int i = index; i < enrollmentcount - 1; i++)
        enrollments[i] = enrollments[i + 1];

    enrollmentcount--;
    rewriteEnrollmentsFile();
    cout << "Enrollment removed successfully.\n";
}

void entergrades()
{
    loadCoursesFromFile(courses, coursecount);
    loadFromFile(students, studentcount);
    loadgradesfromfile(grades, gradecount);

    if (gradecount >= 500)
    {
        cout << "Grade storage is full.\n";
        return;
    }

    grade g;
    cout << "Enter the student ID: ";
    cin >> g.studentid;
    IDvalid(g.studentid);

    if (!studentexists(g.studentid))
    {
        cout << "Student does not exist.\n";
        return;
    }

    char addmore;
    do
    {
        cout << "Enter the course code: ";
        cin >> g.coursecode;

        for (int i = 0; i < static_cast<int>(g.coursecode.length()); i++)
            g.coursecode[i] = static_cast<char>(toupper(static_cast<unsigned char>(g.coursecode[i])));

        if (!courseexists(g.coursecode))
        {
            cout << "Course not found. Add the course in Course Management first.\n";
            return;
        }

        loadEnrollmentsFromFile();
        if (!enrollmentexists(g.studentid, g.coursecode))
        {
            cout << "This student is not enrolled in that course. Enroll the student first.\n";
            return;
        }

        bool duplicateGrade = false;
        for (int i = 0; i < gradecount; i++)
        {
            if (grades[i].studentid == g.studentid && grades[i].coursecode == g.coursecode)
                duplicateGrade = true;
        }

        if (duplicateGrade)
        {
            cout << "A grade for this student and course already exists.\n";
            return;
        }

        cout << "Enter the midterm grade (0-40): ";
        while (!(cin >> g.midterm) || g.midterm < 0 || g.midterm > 40)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid grade. Enter a value from 0 to 40: ";
        }

        cout << "Enter the final exam grade (0-60): ";
        while (!(cin >> g.final) || g.final < 0 || g.final > 60)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid grade. Enter a value from 0 to 60: ";
        }

        grades[gradecount] = g;
        savegradetofile(g);
        gradecount++;

        cout << "Grade added successfully.\n";

        if (gradecount >= 500)
        {
            cout << "Grade storage is full.\n";
            break;
        }

        cout << "Do you want to add another grade for the same student? (Y/N): ";
        cin >> addmore;
    } while (addmore == 'Y' || addmore == 'y');
}

void viewgrades()
{
    loadgradesfromfile(grades, gradecount);

    cout << "All students' grades:\n";
    cout << "Student ID\tCourse Code\tMidterm Grade\tFinal Grade\n";

    if (gradecount == 0)
    {
        cout << "No grades to display.\n";
        return;
    }

    for (int i = 0; i < gradecount; i++)
        cout << grades[i].studentid << "\t\t"
             << grades[i].coursecode << "\t\t"
             << grades[i].midterm << "\t\t"
             << grades[i].final << '\n';
}

double calcweightedpoints(int total)
{
    if (total >= 90) return 4.0;
    if (total >= 85) return 3.7;
    if (total >= 80) return 3.3;
    if (total >= 75) return 3.0;
    if (total >= 70) return 2.7;
    if (total >= 65) return 2.3;
    if (total >= 60) return 2.0;
    if (total >= 50) return 1.0;
    return 0.0;
}

double calculategpa(string studentid)
{
    loadCoursesFromFile(courses, coursecount);
    loadgradesfromfile(grades, gradecount);

    double totalPoints = 0.0;
    int totalHours = 0;

    for (int i = 0; i < gradecount; i++)
    {
        if (grades[i].studentid == studentid)
        {
            int hours = 0;
            for (int j = 0; j < coursecount; j++)
            {
                if (courses[j].code == grades[i].coursecode)
                {
                    hours = courses[j].hours;
                    break;
                }
            }

            if (hours > 0)
            {
                int total = grades[i].midterm + grades[i].final;
                totalPoints += calcweightedpoints(total) * hours;
                totalHours += hours;
            }
        }
    }

    if (totalHours == 0)
        return 0.0;

    return totalPoints / totalHours;
}

void viewgpa()
{
    loadFromFile(students, studentcount);

    string id;
    cout << "Enter the student ID: ";
    cin >> id;
    IDvalid(id);

    if (!studentexists(id))
    {
        cout << "Student does not exist.\n";
        return;
    }

    loadgradesfromfile(grades, gradecount);
    double gpa = calculategpa(id);

    bool hasGrades = false;
    for (int i = 0; i < gradecount; i++)
    {
        if (grades[i].studentid == id)
            hasGrades = true;
    }

    if (!hasGrades)
    {
        cout << "No grades found for this student.\n";
        return;
    }

    cout << "GPA for student " << id << " = " << gpa << '\n';
}

void generatetranscript()
{
    string studentid;
    cout << "Enter the student ID: ";
    cin >> studentid;

    loadFromFile(students, studentcount);
    loadCoursesFromFile(courses, coursecount);
    loadgradesfromfile(grades, gradecount);

    IDvalid(studentid);
    if (!studentexists(studentid))
    {
        cout << "Student not found.\n";
        return;
    }

    student s;
    for (int i = 0; i < studentcount; i++)
    {
        if (students[i].id == studentid)
        {
            s = students[i];
            break;
        }
    }

    cout << "---------------------------------------------------------------\n";
    cout << "                     STUDENT TRANSCRIPT\n";
    cout << "---------------------------------------------------------------\n";
    cout << "Student ID: " << s.id << '\n';
    cout << "Name: " << s.name << '\n';
    cout << "Program: " << s.program << " | Level: " << s.level << '\n';
    cout << "--------------------------------------------------------------------------\n";
    cout << "Course\tTitle\t\t\tCredits\tMid\tFinal\tTotal\tPoints\n";
    cout << "--------------------------------------------------------------------------\n";

    double totalPoints = 0.0;
    int totalHours = 0;
    int courseCounter = 0;

    for (int i = 0; i < gradecount; i++)
    {
        if (grades[i].studentid == studentid)
        {
            int total = grades[i].midterm + grades[i].final;
            double gp = calcweightedpoints(total);
            string title = "Unknown course";
            int hours = 0;

            for (int j = 0; j < coursecount; j++)
            {
                if (courses[j].code == grades[i].coursecode)
                {
                    title = courses[j].title;
                    hours = courses[j].hours;
                    break;
                }
            }

            cout << grades[i].coursecode << '\t' << title << '\t'
                 << hours << '\t' << grades[i].midterm << '\t'
                 << grades[i].final << '\t' << total << '\t' << gp << '\n';

            if (hours > 0)
            {
                totalPoints += gp * hours;
                totalHours += hours;
            }
            courseCounter++;
        }
    }

    if (courseCounter == 0 || totalHours == 0)
    {
        cout << "No grades found for this student.\n";
        return;
    }

    cout << "--------------------------------------------------------------------------\n";
    cout << "Total Credit Hours: " << totalHours << '\n';
    cout << "Cumulative GPA: " << totalPoints / totalHours << '\n';
    cout << "--------------------------------------------------------------------------\n";
}

void listbyGPA(student students[], int studentcount)
{
    loadgradesfromfile(grades, gradecount);
    loadCoursesFromFile(courses, coursecount);

    if (studentcount == 0)
    {
        cout << "No students found.\n";
        return;
    }

    for (int i = 0; i < studentcount - 1; i++)
    {
        for (int j = 0; j < studentcount - i - 1; j++)
        {
            if (calculategpa(students[j].id) < calculategpa(students[j + 1].id))
            {
                student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    cout << "No\tName\t\t\tID\t\tGPA\n";
    for (int i = 0; i < studentcount; i++)
        cout << i + 1 << '\t' << students[i].name << "\t\t"
             << students[i].id << '\t' << calculategpa(students[i].id) << '\n';
}

////////////////////////////////////////////////

void sis()
{
    cout << "\n                 STUDENT INFORMATION SYSTEM\n";
    cout << "1. Student Management\n2. Course Management\n3. Course Enrollment Management\n4. Grades Management\n5. Exit\nEnter your choice: ";
}

void sm()
{
    cout << "\n                 STUDENT MANAGEMENT\n";
    cout << "1. Add New Student\n2. Search Student\n3. Update Student\n4. Delete Student\n5. List All Students\n6. Back to Main Menu\nEnter your choice: ";
}

void ss()
{
    cout << "\n                 SEARCH STUDENT\n";
    cout << "1. Search by Student ID\n2. Search by Name\n3. Search by National ID\n4. Back\nEnter your choice: ";
}

void las()
{
    cout << "\n                 LIST ALL STUDENTS\n";
    cout << "1. Student ID\n2. Name (A-Z)\n3. GPA\n4. Back\nEnter your choice: ";
}

void cm()
{
    cout << "\n                 COURSE MANAGEMENT\n";
    cout << "1. Add New Course\n2. View All Courses\n3. Update Course\n4. Delete Course\n5. Back to Main Menu\nEnter your choice: ";
}

void gm()
{
    cout << "\n                 GRADES MANAGEMENT\n";
    cout << "1. Enter Student Grades\n2. View All Students' Grades\n3. Calculate GPA\n4. Generate Transcript\n5. Back to Main Menu\nEnter your choice: ";
}

void mainmenu()
{
    int n;

    do
    {
        sis();

        if (!(cin >> n))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number.\n";
            continue;
        }

        switch (n)
        {
        case 1:
        {
            int number;
            do
            {
                sm();
                if (!(cin >> number))
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    number = 0;
                    cout << "Invalid input. Enter a number.\n";
                    continue;
                }

                switch (number)
                {
                case 1:
                {
                    int num;
                    cout << "Enter number of students you want to add: ";
                    if (!(cin >> num) || num < 1)
                    {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid number.\n";
                        break;
                    }

                    for (int i = 0; i < num && studentcount < 250; i++)
                        addstudent();

                    if (studentcount >= 250)
                        cout << "Student storage is full.\n";
                    break;
                }
                case 2:
                {
                    int noofsearch;
                    ss();
                    cin >> noofsearch;

                    if (noofsearch == 1)
                    {
                        string searchid;
                        cout << "Enter the student ID to search:\n";
                        cin >> searchid;
                        searchbyid(searchid);
                    }
                    else if (noofsearch == 2)
                    {
                        string searchname;
                        cout << "Enter the student name to search:\n";
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        getline(cin, searchname);
                        searchbyname(searchname);
                    }
                    else if (noofsearch == 3)
                    {
                        string searchnatid;
                        cout << "Enter the student National ID to search:\n";
                        cin >> searchnatid;
                        searchbynatid(searchnatid);
                    }
                    else if (noofsearch != 4)
                    {
                        cout << "Invalid choice.\n";
                    }
                    break;
                }
                case 3:
                {
                    string searchid;
                    updatestudent(students, studentcount, searchid);
                    break;
                }
                case 4:
                {
                    string searchid;
                    deletestudent(students, studentcount, searchid);
                    break;
                }
                case 5:
                {
                    int listby;
                    las();
                    cin >> listby;

                    if (listby == 1)
                        listById(students, studentcount);
                    else if (listby == 2)
                        listalphabetically(students, studentcount);
                    else if (listby == 3)
                        listbyGPA(students, studentcount);
                    else if (listby != 4)
                        cout << "Invalid choice.\n";
                    break;
                }
                case 6:
                    break;
                default:
                    cout << "Invalid choice. Try again.\n";
                }
            } while (number != 6);
            break;
        }

        case 2:
        {
            int nu2;
            do
            {
                cm();
                if (!(cin >> nu2))
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    nu2 = 0;
                    cout << "Invalid input. Enter a number.\n";
                    continue;
                }

                switch (nu2)
                {
                case 1:
                    addcourse();
                    break;
                case 2:
                    viewcourse();
                    break;
                case 3:
                    updatecourse(courses, coursecount);
                    break;
                case 4:
                    deletecourse(courses, coursecount);
                    break;
                case 5:
                    break;
                default:
                    cout << "Invalid choice. Try again.\n";
                }
            } while (nu2 != 5);
            break;
        }

        case 3:
        {
            int ne;
            do
            {
                em();
                if (!(cin >> ne))
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    ne = 0;
                    cout << "Invalid input. Enter a number.\n";
                    continue;
                }

                switch (ne)
                {
                case 1:
                    enrollstudent();
                    break;
                case 2:
                    viewenrollments();
                    break;
                case 3:
                    unenrollstudent();
                    break;
                case 4:
                    break;
                default:
                    cout << "Invalid choice. Try again.\n";
                }
            } while (ne != 4);
            break;
        }

        case 4:
        {
            int n3;
            do
            {
                gm();
                if (!(cin >> n3))
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    n3 = 0;
                    cout << "Invalid input. Enter a number.\n";
                    continue;
                }

                switch (n3)
                {
                case 1:
                    entergrades();
                    break;
                case 2:
                    viewgrades();
                    break;
                case 3:
                    viewgpa();
                    break;
                case 4:
                    generatetranscript();
                    break;
                case 5:
                    break;
                default:
                    cout << "Invalid choice. Try again.\n";
                }
            } while (n3 != 5);
            break;
        }

        case 5:
            cout << "System is exiting.\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (n != 5);
}

int main()
{
    loadFromFile(students, studentcount);
    loadCoursesFromFile(courses, coursecount);
    loadgradesfromfile(grades, gradecount);
    loadEnrollmentsFromFile();

    mainmenu();
    return 0;
}
