#include <iostream>

#include "singly_linked_list.hpp"

int main() {
  SinglyLinkedList<int> sll;
  sll.PushBack(10);
  sll.PushBack(20);
  sll.PushBack(30);

  std::cout << sll.PopFront() << std::endl;
  std::cout << sll.PopFront() << std::endl;

  return 0;
}
