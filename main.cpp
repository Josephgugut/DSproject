
#include <iostream> //cin and cout avaliable 
#include <string> //makes our name an ddepartment a string
#include <limits> //for cin.ignore() to clear the input buffer maximum size

using namespace std;// allow names cin cout and string to be used without std:: prefix

// Student information
struct Student {
    int id;
    string name;
    string department;
    int year;
    double gpa;
};

// Doubly linked list node
struct Node {
    Student data;//data of the student
    Node* next;//stores the address of the next node in the list
    Node* prev;//stores the address of the previous node in the list
};

class StudentList {//class to manage the student list
private://protect internal ppointers from being accessed directly from outside the class
    Node* head;//stores the address of the first node in the list
    Node* tail;//stores the address of the last node in the list

public:// insertion,searching, updating, deletion, and display.

    // Constructor
    StudentList() {
        head = nullptr;
        tail = nullptr;
    }

    // Prevent shallow copying of owned pointers//the orginal can not be modified (const)
    StudentList(const StudentList&) = delete; //coppy constructor is deleted to prevent shallow copying of the list. This avoids issues with multiple lists trying to manage the same nodes.
//copy pointer addresses, not duplicate the nodes.
    StudentList& operator=(const StudentList&) = delete;//copy assignment operator is deleted to prevent shallow copying of the list. This avoids issues with multiple lists trying to manage the same nodes.

    // Destructor
    ~StudentList() {//destructor to free memory when the list(student1) is no longer needed
        Node* current = head;

        while (current != nullptr) {
            Node* nextNode = current->next;

            delete current;

            current = nextNode;
        }
    }

    // Count students
    int countStudents() const {
        int count = 0;

        Node* current = head;

        while (current != nullptr) {
            count++;

            current = current->next;
        }

        return count;
    }

    // Search student by ID
    Node* searchByID(int id) const { //const will not modify the list, and it returns a pointer to the node containing the student with the specified ID, or nullptr if not found.
        Node* current = head;

        while (current != nullptr) {

            if (current->data.id == id) {
                return current;
            }

            current = current->next;
        }

        return nullptr;
    }

    // Check duplicate ID
    bool isDuplicateID(int id) const {
        return searchByID(id) != nullptr;
    }

    // Display one student
    void displayStudent(const Student& student) const {

        cout << "\nStudent ID: " << student.id;
        cout << "\nName: " << student.name;
        cout << "\nDepartment: " << student.department;
        cout << "\nYear: " << student.year;
        cout << "\nGPA: " << student.gpa;

        cout << "\n-------------------------\n";
    }

    // Add student at beginning
    void addAtBeginning(const Student& student) {

        if (isDuplicateID(student.id)) {
            cout << "Duplicate ID is not allowed.\n";
            return;
        }

        Node* newNode = new Node;

        newNode->data = student;
        newNode->prev = nullptr;
        newNode->next = head;

        if (head != nullptr) {
            head->prev = newNode;
        } else {
            tail = newNode;
        }

        head = newNode;

        cout << "Student added successfully.\n";
    }

    // Add student at end
    void addAtEnd(const Student& student) {

        if (isDuplicateID(student.id)) {
            cout << "Duplicate ID is not allowed.\n";
            return;
        }

        Node* newNode = new Node;

        newNode->data = student;
        newNode->next = nullptr;
        newNode->prev = tail;

        if (tail != nullptr) {
            tail->next = newNode;
        } else {
            head = newNode;
        }

        tail = newNode;

        cout << "Student added successfully.\n";
    }

    // Insert at a specific position (1-based)
    void insertAtPosition(
        const Student& student,
        int position
    ) {

        int total = countStudents();

        if (position < 1 || position > total + 1) {
            cout << "Invalid position.\n";
            return;
        }

        if (isDuplicateID(student.id)) {
            cout << "Duplicate ID is not allowed.\n";
            return;
        }

        // Insert at beginning
        if (position == 1) {
            addAtBeginning(student);
            return;
        }

        // Insert at end
        if (position == total + 1) {
            addAtEnd(student);
            return;
        }

        // Locate the node currently at the position
        Node* current = head;

        for (int i = 1; i < position; i++) {
            current = current->next;//moves the pointer to the next node in the list until it reaches the desired position
        }//stopes at current 

        // Create new node
        Node* newNode = new Node;

        newNode->data = student;

        // Connect the new node
        newNode->next = current;
        newNode->prev = current->prev;

        current->prev->next = newNode;
        current->prev = newNode;

        cout << "Student inserted successfully.\n";
    }
    // Display from head to tail
    void displayForward() const {

        if (head == nullptr) {
            cout << "The list is empty.\n";
            return;
        }

        Node* current = head;

        while (current != nullptr) {

            displayStudent(current->data);

            current = current->next;
        }
    }

    // Display from tail to head
    void displayBackward() const {

        if (tail == nullptr) {
            cout << "The list is empty.\n";
            return;
        }

        Node* current = tail;

        while (current != nullptr) {

            displayStudent(current->data);

            current = current->prev;
        }
    }

    // Update student information
    void updateStudent(int id) {

        Node* target = searchByID(id);

        if (target == nullptr) {
            cout << "Student not found.\n";
            return;
        }

        cout << "Enter new full name: ";
        getline(cin, target->data.name);

        cout << "Enter new department: ";
        getline(cin, target->data.department);

        cout << "Enter new academic year: ";

        while (!(cin >> target->data.year) ||
               target->data.year < 1) {

            cout << "Invalid year. Enter again: ";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );
        }

        cout << "Enter new GPA (0-4): ";

        while (!(cin >> target->data.gpa) ||
               target->data.gpa < 0 ||
               target->data.gpa > 4) {

            cout << "Invalid GPA. Enter again: ";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );
        }

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );

        cout << "Student updated successfully.\n";
    }

    // Delete student by ID
    void deleteStudent(int id) {

        Node* target = searchByID(id);

        if (target == nullptr) {
            cout << "Student not found.\n";
            return;
        }

        // Update previous node or head
        if (target->prev != nullptr) {

            target->prev->next = target->next;

        } else {

            head = target->next;
        }

        // Update next node or tail
        if (target->next != nullptr) {

            target->next->prev = target->prev;

        } else {

            tail = target->prev;
        }

        // Release memory
        delete target;

        cout << "Student deleted successfully.\n";
    }
};

// Input student information
Student inputStudent() {

    Student student;

    cout << "Enter Student ID: ";
    cin >> student.id;

    cin.ignore(
        numeric_limits<streamsize>::max(),
        '\n'
    );

    cout << "Enter Full Name: ";
    getline(cin, student.name);

    cout << "Enter Department: ";
    getline(cin, student.department);

    cout << "Enter Academic Year: ";

    while (!(cin >> student.year) ||
           student.year < 1) {

        cout << "Invalid year. Enter again: ";

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );
    }

    cout << "Enter GPA (0-4): ";

    while (!(cin >> student.gpa) ||
           student.gpa < 0 ||
           student.gpa > 4) {

        cout << "Invalid GPA. Enter again: ";

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );
    }

    cin.ignore(
        numeric_limits<streamsize>::max(),
        '\n'
    );

    return student;
}

// Main function
int main() {

    StudentList list;

    int choice = -1;
    int id;
    int position;

    do {

        cout << "\n====================================\n";
        cout << "      STUDENT MANAGEMENT SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Add Student at Beginning\n";
        cout << "2. Add Student at End\n";
        cout << "3. Insert Student at Position\n";
        cout << "4. Display Forward\n";
        cout << "5. Display Backward\n";
        cout << "6. Search Student by ID\n";
        cout << "7. Update Student\n";
        cout << "8. Delete Student\n";
        cout << "9. Count Students\n";
        cout << "10. Exit\n";

        cout << "====================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {

            cout << "Invalid input. Enter a number.\n";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            continue;
        }

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );

        switch (choice) {

            // Add at beginning
            case 1: {

                Student student = inputStudent();

                list.addAtBeginning(student);

                break;
            }

            // Add at end
            case 2: {

                Student student = inputStudent();

                list.addAtEnd(student);

                break;
            }

            // Insert at position
            case 3: {

                Student student = inputStudent();

                cout << "Enter position: ";

                if (!(cin >> position)) {

                    cout << "Invalid position input.\n";

                    cin.clear();

                    cin.ignore(
                        numeric_limits<streamsize>::max(),
                        '\n'
                    );

                    break;
                }

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                list.insertAtPosition(student, position);

                break;
            }

            // Display forward
            case 4:

                list.displayForward();

                break;

            // Display backward
            case 5:

                list.displayBackward();

                break;

            // Search by ID
            case 6: {

                cout << "Enter Student ID to search: ";

                if (!(cin >> id)) {

                    cout << "Invalid ID input.\n";

                    cin.clear();

                    cin.ignore(
                        numeric_limits<streamsize>::max(),
                        '\n'
                    );

                    break;
                }

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                Node* found = list.searchByID(id);

                if (found != nullptr) {

                    cout << "Student found:\n";

                    list.displayStudent(found->data);

                } else {

                    cout << "Student not found.\n";
                }

                break;
            }

            // Update student
            case 7: {

                cout << "Enter Student ID to update: ";

                if (!(cin >> id)) {

                    cout << "Invalid ID input.\n";

                    cin.clear();

                    cin.ignore(
                        numeric_limits<streamsize>::max(),
                        '\n'
                    );

                    break;
                }

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                list.updateStudent(id);

                break;
            }

            // Delete student
            case 8: {

                cout << "Enter Student ID to delete: ";

                if (!(cin >> id)) {

                    cout << "Invalid ID input.\n";

                    cin.clear();

                    cin.ignore(
                        numeric_limits<streamsize>::max(),
                        '\n'
                    );

                    break;
                }

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                list.deleteStudent(id);

                break;
            }

            // Count students
            case 9:

                cout << "Total students: "
                     << list.countStudents()
                     << "\n";

                break;

            // Exit
            case 10:

                cout << "Exiting program...\n";

                break;

            // Invalid menu option
            default:

                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 10);

    return 0;
}
