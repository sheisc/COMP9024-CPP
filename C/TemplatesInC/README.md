> **C++ port** of COMP9024/C/TemplatesInC (C++17, standard library only). Sources are in `src/*.cpp` and `src/*.hpp`.
> Build and run: `make && ./main` (compiled with `g++ -std=c++17 -g -Wall`). Clean: `make clean`.

# Vector Templates In C

In this project, we will explore the process of implementing a vector template in C.

Vectors are sequence containers that represent arrays, capable of dynamically changing in size.

Macros can be used to implement vector templates in C, enabling compile-time polymorphism.

However, [C++ templates](https://www.geeksforgeeks.org/vector-in-cpp-stl/) offer stronger type checking compared to C macros.

**Example**

In this C++ port, the macro "template" of the C version is replaced by a real C++ class template (`template <typename T, long INITIAL_VECTOR_SIZE> class Vector`).

```C++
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
```

**Output**
```sh
TemplatesInC$ ./main
10 20 
300.000000 3.140000
```

More details are given in [Vector.cpp](./src/Vector.cpp) and [Vector.hpp](./src/Vector.hpp).

