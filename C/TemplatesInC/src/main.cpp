#include <cstdio>
#include "Vector.hpp"

/*
    In C, we needed one PrintVector(type) function per type (PrintlongVector(), PrintdoubleVector()).
    In C++, a function template plus overloading of a small helper does the job.
 */
static void PrintItem(long item) {
    std::printf("%ld ", item);
}

static void PrintItem(double item) {
    std::printf("%f ", item);
}

template <typename T, long N>
void PrintVector(const Vector<T, N> &vec) {
    for (long i = 0; i < vec.Size(); i++) {
        PrintItem(vec.Get(i));
    }
    std::printf("\n");
}


int main() {
    // a vector of integers
    {
        Vector<long, 64> vec1;
        vec1.Append(10);
        vec1.Append(20);
        PrintVector(vec1);
    }   // vec1 is released here (RAII), like ReleaseVector(long)(pVec1)

    // a vector of doubles
    {
        Vector<double, 32> vec2;
        vec2.Append(300.0);
        vec2.Append(3.14);
        PrintVector(vec2);
    }   // vec2 is released here
    return 0;
}
