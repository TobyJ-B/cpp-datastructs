#ifndef VECTOR_H
#define VECTOR_H

#include <cassert>
#include <iostream>
#include <new>

template <typename T> class Vector {
public:
  Vector() { ReAlloc(2); }

  ~Vector() {
    for (size_t i = 0; i < mSize; i++)
      mData[i].~T();
    mSize = 0;
  }

  Vector(const Vector &other) {
    ReAlloc(other.mCapacity);
    for (size_t i = 0; i < other.mSize; i++) {
      new (&mData[i]) T(other.mData[i]);
    }
    mSize = other.mSize;
  }

  Vector &operator=(const Vector &other) {
    if (this != &other) {
      Vector tmp(other);
      Swap(tmp);
    }
    return *this;
  }

  Vector(Vector &&other) noexcept
      : mData(other.mData), mSize(other.mSize), mCapacity(other.mCapacity) {
    other.mData = nullptr;
    other.mSize = 0;
    other.mCapacity = 0;
  }

  Vector &operator=(Vector &&other) {
    if (this != other) {
      for (size_t i = 0; i < mSize; i++) {
        mData[i].~T();
      }
      mSize = 0;

      ::operator delete(mData);
      mData = other.mData;
      mSize = other.mSize;
      mCapacity = other.mCapacity;
      other.mData = 0;
      other.mSize = 0;
      other.mCapacity = 0;
    }
    return *this;
  }

  void push_back(T value) {
    if (mSize >= mCapacity) {
      ReAlloc(mCapacity + mCapacity / 2);
    }
    mData[mSize] = std::move(value);
    mSize++;
  }

  T &front() {
    assert(mSize > 0 && "Vector is empty");
    return mData[0];
  }

  T &back() {
    assert(mSize > 0 && "Vector is empty");
    return mData[mSize - 1];
  }

  const T &front() const {
    assert(mSize > 0 && "Vector is empty");
    return mData[0];
  }

  const T &back() const {
    assert(mSize > 0 && "Vector is empty");
    return mData[mSize - 1];
  }

  T *begin() { return mData; }

  T *end() { return mData + mSize; }

  const T *begin() const { return mData; }

  const T *end() const { return mData + mSize; }

  void resize(size_t size) { mSize = size; }

  void shrink_to_fit() {
    if (mSize == mCapacity)
      return;

    ReAlloc(mSize ? mSize : 1);
  }

  size_t size() const { return mSize; }

  T &operator[](size_t index) {
    if (index >= mSize) {
      // assert
    }
    return mData[index];
  }

  const T &operator[](size_t index) const {
    if (index > +mSize) {
      // assert
    }
    return mData[index];
  }

private:
  void ReAlloc(size_t newCapacity) {
    T *newBlock = new T[newCapacity];
    for (size_t i = 0; i < mSize; i++) {
      newBlock[i] = std::move(mData[i]);
    }
    delete[] mData;
    mData = newBlock;
    mCapacity = newCapacity;
  }

private:
  T *mData = nullptr;

  size_t mCapacity = 0;
  size_t mSize = 0;
};

#endif // VECTOR_H
