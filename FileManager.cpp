#include "FileManager.h"
#include "Logic.h"
#include "Student.h"
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

void CreateFile(const string& filename) {
    ofstream f(filename, ios::binary);
    if (!f) return;

    Student arr[] = {
        { "Zubenko", 1, KN, 5, 4, {5} },
        { "Antonov", 2, ME, 4, 5, {4} },
        { "Bojko",   1, KN, 5, 5, {5} },
        { "Ivanov",  3, KN, 3, 4, {3} } 
    };

    f.write((char*)arr, sizeof(arr));
    f.close();
    cout << "File created (unsorted).\n";
}

void PrintFile(const string& filename) {
    ifstream f(filename, ios::binary);
    Student s;
    const char* specs[] = { "KN", "INF", "ME", "FI", "TN" };

    cout << "\n--- File Content ---\n";
    while (f.read((char*)&s, sizeof(Student))) {
        cout << specs[s.spec] << " | Math: " << s.math << " | " << s.surname << endl;
    }
    f.close();
}

Student ReadAt(fstream& f, int idx) {
    f.seekg(idx * sizeof(Student));
    Student s;
    f.read((char*)&s, sizeof(Student));
    return s;
}

void WriteAt(fstream& f, int idx, const Student& s) {
    f.seekp(idx * sizeof(Student));
    f.write((char*)&s, sizeof(Student));
}

void SortFile(const string& filename) {
    fstream f(filename, ios::binary | ios::in | ios::out);
    if (!f) { cerr << "Error opening file!\n"; return; }

    f.seekg(0, ios::end);
    int n = f.tellg() / sizeof(Student);

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            Student s1 = ReadAt(f, j);
            Student s2 = ReadAt(f, j + 1);

            if (CompareStudents(s1, s2) > 0) {
                WriteAt(f, j, s2);
                WriteAt(f, j + 1, s1);
            }
        }
    }
    f.close();
}

void BinarySearch(const string& filename) {
    ifstream f(filename, ios::binary);
    f.seekg(0, ios::end);
    int n = f.tellg() / sizeof(Student);

    Student key;
    int specInt;
    cout << "\nBinary Search:\nEnter Specialty (0-KN, 1-INF...), Math Grade, Surname: ";
    cin >> specInt >> key.math >> key.surname;
    key.spec = (Specialty)specInt;

    int L = 0, R = n - 1;
    bool found = false;

    while (L <= R) {
        int m = (L + R) / 2;

        f.seekg(m * sizeof(Student));
        Student current;
        f.read((char*)&current, sizeof(Student));

        int res = CompareStudents(current, key);

        if (res < 0)      L = m + 1;
        else if (res > 0) R = m - 1;
        else {
            cout << ">>> FOUND: " << current.surname << " at index " << m << endl;
            found = true;
            break;
        }
    }

    if (!found) cout << "Not found.\n";
    f.close();
}