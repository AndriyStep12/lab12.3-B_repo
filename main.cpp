#include <iostream>
#include "FileManager.h"

int main() {
    std::string fname = "lab12_3b.bin";
    std::cout << "=== Lab 12.3 B (Variant 25) ===\n";

    CreateFile(fname);
    PrintFile(fname);

    std::cout << "Sorted:\n";
    SortFile(fname);
    PrintFile(fname);

    BinarySearch(fname);

    return 0;
}