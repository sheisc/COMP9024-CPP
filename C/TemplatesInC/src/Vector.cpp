#include <cassert>
#include <utility>   // std::move
#include "Vector.hpp"

/*
    Definition of a vector template in C++
 */
template <typename T, long INITIAL_VECTOR_SIZE>
Vector<T, INITIAL_VECTOR_SIZE>::Vector()
    : capacity(INITIAL_VECTOR_SIZE), count(0), pItems(new T[INITIAL_VECTOR_SIZE]) {
}

template <typename T, long INITIAL_VECTOR_SIZE>
void Vector<T, INITIAL_VECTOR_SIZE>::IncreaseCapacity() {
    std::unique_ptr<T[]> newItems(new T[capacity * 2]);
    for (long i = 0; i < capacity; i++) {
        newItems[i] = pItems[i];
    }
    capacity *= 2;
    // the old buffer is released when it is replaced
    pItems = std::move(newItems);
}

template <typename T, long INITIAL_VECTOR_SIZE>
void Vector<T, INITIAL_VECTOR_SIZE>::Add(long index, T element) {
    assert(index >= 0 && index <= count);
    if (capacity == count) {
        IncreaseCapacity();
    }
    for (long i = count - 1; i >= index; i--) {
        pItems[i + 1] = pItems[i];
    }
    pItems[index] = element;
    count++;
}

template <typename T, long INITIAL_VECTOR_SIZE>
void Vector<T, INITIAL_VECTOR_SIZE>::Append(T element) {
    Add(count, element);
}

template <typename T, long INITIAL_VECTOR_SIZE>
T Vector<T, INITIAL_VECTOR_SIZE>::Remove(long index) {
    assert(index >= 0 && index < count);
    T element = pItems[index];
    for (long i = index + 1; i < count; i++) {
        pItems[i - 1] = pItems[i];
    }
    count--;
    return element;
}

template <typename T, long INITIAL_VECTOR_SIZE>
T Vector<T, INITIAL_VECTOR_SIZE>::Get(long index) const {
    assert(index >= 0 && index < count);
    return pItems[index];
}

template <typename T, long INITIAL_VECTOR_SIZE>
T Vector<T, INITIAL_VECTOR_SIZE>::Set(long index, T element) {
    assert(index >= 0 && index < count);
    T old = pItems[index];
    pItems[index] = element;
    return old;
}

template <typename T, long INITIAL_VECTOR_SIZE>
long Vector<T, INITIAL_VECTOR_SIZE>::Size() const {
    return count;
}

/*
    In C:   VectorDefinition(long, 64);   VectorDefinition(double, 32);

    In C++: explicit instantiation of the class template
 */
template class Vector<long, 64>;

template class Vector<double, 32>;
