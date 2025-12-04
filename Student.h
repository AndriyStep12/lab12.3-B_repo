#pragma once

enum Specialty { KN, INF, ME, FI, TN };

union ThirdGrade {
    int programming;
    int num_methods;
    int pedagogy;
};

struct Student {
    char surname[50];
    int course;
    Specialty spec;
    int phys;
    int math;
    ThirdGrade grade3;
};