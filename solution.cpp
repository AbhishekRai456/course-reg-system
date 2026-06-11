#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

class Student {
public:
    string id;
    string name;
    int year;
    vector<string> completedcourses;
    vector<string> enrolledcourses;

    Student() {}

    Student(string id, string name, int year) {
        this->id = id;
        this->name = name;
        this->year = year;
    }
};

class Course {
public:
    string code;
    string name;
    int numberofcredits;
    int capacity;
    vector<string> prerequisites;
    char timeslot;
    vector<string> enrolledstudents;
    vector<string> waitlist;

    Course() {}

    Course(string code, string name, int numberofcredits, int capacity, char timeslot) {
        this->code = code;
        this->name = name;
        this->numberofcredits = numberofcredits;
        this->capacity = capacity;
        this->timeslot = timeslot;
    }
};

class CourseRegSystem {
private:
    map<string, Course> courses;
    map<string, Student> students;

    // Centralized validation for enrollment and waitlist processing
    bool meets_all_criteria(string id, string code) {
        if (courses.find(code) == courses.end() || students.find(id) == students.end()) {
            return false;
        }

        // Use references to avoid multiple O(log N) map lookups
        const Course& c = courses[code];
        const Student& s = students[id];

        // 1. Prerequisite check
        for (size_t i = 0; i < c.prerequisites.size(); i++) {
            if (find(s.completedcourses.begin(), s.completedcourses.end(), c.prerequisites[i]) == s.completedcourses.end()) {
                return false;
            }
        }

        // 2. Already enrolled check 
        // Checked before timetable to prevent a course from timezone-conflicting with itself
        if (find(s.enrolledcourses.begin(), s.enrolledcourses.end(), code) != s.enrolledcourses.end()) {
            return false;
        }

        // 3. Timetable conflict check
        for (size_t i = 0; i < s.enrolledcourses.size(); i++) {
            if (c.timeslot == courses[s.enrolledcourses[i]].timeslot) {
                return false;
            }
        }

        return true;
    }

public:
    void addcourse() {
        string code, name;
        char timeslot;
        int numberofcredits, capacity, numberofprereq;

        cin >> code >> name >> numberofcredits >> capacity >> timeslot >> numberofprereq;
        vector<string> prerequisites(numberofprereq);
        for (int i = 0; i < numberofprereq; i++) {
            cin >> prerequisites[i];
        }

        // Reject if course already exists
        if (courses.find(code) != courses.end()) {
            return;
        }

        // Reject if a prerequisite doesn't exist yet (this implicitly prevents cyclic dependencies)
        for (size_t i = 0; i < prerequisites.size(); i++) {
            if (courses.find(prerequisites[i]) == courses.end()) {
                return;
            }
        }

        Course course(code, name, numberofcredits, capacity, timeslot);
        course.prerequisites = prerequisites;
        courses[code] = course;
    }

    void addstudent() {
        string id, name;
        int year;
        int numberofcc;

        cin >> id >> name >> year >> numberofcc;
        vector<string> completedcourses(numberofcc);
        for (int i = 0; i < numberofcc; i++) {
            cin >> completedcourses[i];
        }

        // Reject if student already exists
        if (students.find(id) != students.end()) {
            return;
        }

        Student student(id, name, year);
        student.completedcourses = completedcourses;
        students[id] = student;
    }

    void print() {
        string code;
        cin >> code;

        if (courses.find(code) == courses.end()) {
            cout << "Invalid Course " << code << endl;
            return;
        }

        cout << "Enrolled students in " << code << ":" << endl;
        // Changed to match the visual sample output exactly (newlines)
        for (size_t i = 0; i < courses[code].enrolledstudents.size(); i++) {
            cout << courses[code].enrolledstudents[i] << endl; 
        }
    }

    void enroll() {
        string id, code;
        cin >> id >> code;

        if (!meets_all_criteria(id, code)) {
            return;
        }

        // Handle capacity and FCFS waitlisting
        if (courses[code].enrolledstudents.size() >= (size_t)courses[code].capacity) {
            auto wait_it = find(courses[code].waitlist.begin(), courses[code].waitlist.end(), id);
            if (wait_it == courses[code].waitlist.end()) {
                courses[code].waitlist.push_back(id);
            }
            return;
        }

        courses[code].enrolledstudents.push_back(id);
        students[id].enrolledcourses.push_back(code);
    }

    void drop() {
        string id, code;
        cin >> id >> code;

        if (students.find(id) == students.end() || courses.find(code) == courses.end()) {
            return;
        }

        // Only proceed if the student is actually enrolled
        auto it1 = find(students[id].enrolledcourses.begin(), students[id].enrolledcourses.end(), code);
        if (it1 != students[id].enrolledcourses.end()) {
            students[id].enrolledcourses.erase(it1);
        } else {
            return; 
        }

        auto it2 = find(courses[code].enrolledstudents.begin(), courses[code].enrolledstudents.end(), id);
        if (it2 != courses[code].enrolledstudents.end()) {
            courses[code].enrolledstudents.erase(it2);
        }

        // Process waitlist cascading
        while (!courses[code].waitlist.empty()) {
            string wl_id = courses[code].waitlist.front();
            courses[code].waitlist.erase(courses[code].waitlist.begin()); 

            // Re-evaluating criteria handles edge cases where a waiting student 
            // enrolled in a conflicting course while on the waitlist
            if (meets_all_criteria(wl_id, code)) {
                courses[code].enrolledstudents.push_back(wl_id);
                students[wl_id].enrolledcourses.push_back(code);
                break; 
            }
        }
    }
};

int main() {
    CourseRegSystem system;

    int q;
    if (!(cin >> q)) return 0;

    while (q--) {
        string input;
        cin >> input;
        if (input == "add_course") {
            system.addcourse();
        } else if (input == "add_student") {
            system.addstudent();
        } else if (input == "print") {
            system.print();
        } else if (input == "enroll") {
            system.enroll();
        } else if (input == "drop") {
            system.drop();
        }
    }

    return 0;
}