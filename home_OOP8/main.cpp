#include <iostream>
#include "Array.h"

int main() {
    Array<int> arr(3, 2);

    arr.SetAt(0, 10);
    arr.SetAt(1, 20);
    arr.SetAt(2, 30);

    arr.Add(40);
    arr.InsertAt(15, 1);
    arr.RemoveAt(2);

    std::cout << "Array: ";
    for (int i = 0; i < arr.GetSize(); i++)
        std::cout << arr[i] << " ";

    std::cout << "\nSize: " << arr.GetSize();
    std::cout << "\nUpperBound: " << arr.GetUpperBound() << "\n";

    return 0;
}
