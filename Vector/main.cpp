#include <iostream>

#include "vector.h"

template <typename T> void printVector(const Vector<T> vector) {
  for (size_t i = 0; i < vector.size(); i++) {
    std::cout << vector[i] << std::endl;
  }
}

int main() {
  Vector<std::string> vector;
  vector.push_back("First");
  vector.push_back("Second");
  vector.push_back("Third");
  vector.push_back("First");
  vector.push_back("Second");
  vector.push_back("Third");

	printVector(vector);

  return 0;
}
