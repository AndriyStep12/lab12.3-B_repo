#include "Logic.h"
#include <cstring>

int CompareStudents(const Student& a, const Student& b) {
    if (a.spec != b.spec) {
        return a.spec - b.spec;
    }

    if (a.math != b.math) {
        return a.math - b.math;
    }

    return strcmp(a.surname, b.surname);
}