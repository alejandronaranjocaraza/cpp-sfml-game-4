#include <iostream>

int main() {
  const int* ptr = new int(3);
  std::cout << *ptr << std::endl;
  delete ptr;
  std::cout << *ptr << std::endl;
}
