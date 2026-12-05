#ifndef VECTOR_HPP
#define VECTOR_HPP

#include <memory>   // std::unique_ptr

/*
    In C, we used macros (e.g., VectorDeclaration(type) and VectorDefinition(type, INITIAL_VECTOR_SIZE))
    to "generate" one set of functions per element type (longVectorAdd(), doubleVectorAdd(), ...).

    In C++, a class template does this job for us, with real type checking:

        Vector<long>      corresponds to   struct Vector(long),   i.e., struct longVector
        Vector<double>    corresponds to   struct Vector(double), i.e., struct doubleVector

    The compiler instantiates Vector<T> for each type T we use.

    Template function names in C          Member functions in C++
    ---------------------------------     -----------------------
    CreateVector(type)                    constructor  Vector()
    ReleaseVector(type)                   destructor   ~Vector()   (RAII)
    VectorAdd(type)                       Add()
    VectorAppend(type)                    Append()
    VectorRemove(type)                    Remove()
    VectorGet(type)                       Get()
    VectorSet(type)                       Set()
    VectorSize(type)                      Size()
 */

/*
    Declaration of a vector template in C++
 */
template <typename T, long INITIAL_VECTOR_SIZE = 64>
class Vector {
public:
    Vector();
    ~Vector() = default;  // std::unique_ptr releases pItems automatically

    // copying is not needed in this project
    Vector(const Vector &) = delete;
    Vector &operator=(const Vector &) = delete;

    void Add(long index, T element);

    void Append(T element);

    T Remove(long index);

    T Get(long index) const;

    T Set(long index, T element);

    long Size() const;

private:
    void IncreaseCapacity();

    long capacity;
    long count;
    std::unique_ptr<T[]> pItems;
};

/*
    In C:  VectorDeclaration(long);  VectorDeclaration(double);

    In C++, 'extern template' tells the compiler that these instantiations
    are defined (explicitly instantiated) in Vector.cpp.
 */
extern template class Vector<long, 64>;
extern template class Vector<double, 32>;

#if 0
struct BinaryTree {
    struct BinaryTree *left;
    struct BinaryTree *right;
    long key;
};
typedef struct BinaryTree *BinaryTreePtr;
extern template class Vector<BinaryTreePtr>;
#endif

#endif
