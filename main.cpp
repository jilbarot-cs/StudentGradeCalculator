
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
#include <sstream>
using namespace std;

struct Student {
    string name;
    double assignment;
    double exam;
    double finalScore;
    char grade;
};

double getScore(string message) {
    double score;
    string input;

    while (true) {
        cout << message;
        getline(cin, input);

        stringstream ss(input);

        if (ss >> score && !(ss >> input) &&
            score >= 0 && score <= 100) {
            return score;
        }

        cout << "Invalid input! Enter a number from 0 to 100.\n";
    }
}

int getStudentCount() {
    int count;
    string input;

    while (true) {
        cout << "Enter number of students: ";
        getline(cin, input);

        stringstream ss(input);

        if (ss >> count && !(ss >> input) && count > 0) {
            return count;
        }

        cout << "Please enter a valid positive whole number.\n";
    }
}

char calculateGrade(double score) {
    if (score >= 90)
        return 'A';
    else if (score >= 80)
        return 'B';
    else if (score >= 70)
        return 'C';
    else if (score >= 60)
        return 'D';
    else
        return 'F';
}

void displayStudent(const Student& student) {
    cout << "\nStudent: " << student.name << endl;
    cout << "Final Score: " << student.finalScore << "%" << endl;
    cout << "Letter Grade: " << student.grade << endl;

    if (student.finalScore >= 60)
        cout << "Status: PASS" << endl;
    else
        cout << "Status: FAIL" << endl;
}

void displaySummary(const vector<Student>& students) {
    double total = 0;
    double highest = students[0].finalScore;
    double lowest = students[0].finalScore;

    int gradeA = 0, gradeB = 0, gradeC = 0;
    int gradeD = 0, gradeF = 0;
    int passed = 0;

    for (const Student& student : students) {
        total += student.finalScore;

        if (student.finalScore > highest)
            highest = student.finalScore;

        if (student.finalScore < lowest)
            lowest = student.finalScore;

        if (student.finalScore >= 60)
            passed++;

        switch (student.grade) {
            case 'A': gradeA++; break;
            case 'B': gradeB++; break;
            case 'C': gradeC++; break;
            case 'D': gradeD++; break;
            case 'F': gradeF++; break;
        }
    }

    cout << "\n========== CLASS SUMMARY ==========\n";

    cout << "Students processed: " << students.size() << endl;

    cout << fixed << setprecision(2);
    cout << "Class average: " << total / students.size() << "%\n";
    cout << "Highest score: " << highest << "%\n";
    cout << "Lowest score: " << lowest << "%\n";

    cout << "\nStudents passed: " << passed << endl;
    cout << "Students failed: " << students.size() - passed << endl;

    cout << "\n---------- GRADE DISTRIBUTION ----------\n";
    cout << "A: " << gradeA << endl;
    cout << "B: " << gradeB << endl;
    cout << "C: " << gradeC << endl;
    cout << "D: " << gradeD << endl;
    cout << "F: " << gradeF << endl;

    cout << "=======================================\n";
}

int main() {
    char choice;

    do {
        vector<Student> students;

        cout << "\n====================================\n";
        cout << "       STUDENT GRADE CALCULATOR\n";
        cout << "====================================\n";
        cout << "Assignment Weight: 40%\n";
        cout << "Exam Weight: 60%\n\n";

        int numberOfStudents = getStudentCount();

        for (int i = 1; i <= numberOfStudents; i++) {
            Student student;

            cout << "\n---------- STUDENT " << i << " ----------\n";

            do {
                cout << "Enter student full name: ";
                getline(cin, student.name);

                if (student.name.empty())
                    cout << "Name cannot be empty!\n";

            } while (student.name.empty());

            student.assignment = getScore("Enter assignment score (0-100): ");
            student.exam = getScore("Enter exam score (0-100): ");

            student.finalScore =
                student.assignment * 0.40 +
                student.exam * 0.60;

            student.grade = calculateGrade(student.finalScore);

            displayStudent(student);

            students.push_back(student);
        }

        displaySummary(students);

        cout << "\nCalculate another class? (y/n): ";
        string answer;
        getline(cin, answer);

        choice = answer.empty() ? 'n' : answer[0];

    } while (choice == 'y' || choice == 'Y');

    cout << "\nThank you for using Student Grade Calculator!\n";

    return 0;
}
