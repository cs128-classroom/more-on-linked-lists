// clang-format off
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
//  Written By : <Your Name>                  Environment : ubuntu:bionic               //
//  Date ......: <00/00/00>                      Compiler ...: clang-10                    //
/////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////
// clang-format on
/////////////////////////////////////////////////////////////////////////////////////////////
//                             Framework Set-up //
/////////////////////////////////////////////////////////////////////////////////////////////
#ifndef CATCH_CONFIG_MAIN
#  define CATCH_CONFIG_MAIN
#endif
#include "catch.hpp"
/////////////////////////////////////////////////////////////////////////////////////////////
//                                 Includes //
/////////////////////////////////////////////////////////////////////////////////////////////
#include <stdexcept>
#include <vector>

#define private public  // break encapsulation
#include "singly_linked_list.hpp"
#undef private

/////////////////////////////////////////////////////////////////////////////////////////////
//                             Helpers/Constants //
/////////////////////////////////////////////////////////////////////////////////////////////
template <typename T>
void PushBackAll(SinglyLinkedList<T>& list, std::initializer_list<T> values) {
  for (const T& value : values) {
    list.PushBack(value);
  }
}

template <typename T>
std::vector<T> ToVector(const SinglyLinkedList<T>& list) {
  std::vector<T> values;
  Node<T>* current = list.head_;
  while (current != nullptr) {
    values.push_back(current->data);
    current = current->next;
  }
  return values;
}

template <typename T>
bool IsTailValid(const SinglyLinkedList<T>& list) {
  if (list.head_ == nullptr) {
    return list.tail_ == nullptr;
  }

  Node<T>* current = list.head_;
  while (current->next != nullptr) {
    current = current->next;
  }

  return current == list.tail_ && list.tail_->next == nullptr;
}

template <typename T>
bool HasDistinctValues(const SinglyLinkedList<T>& list) {
  for (Node<T>* outer = list.head_; outer != nullptr; outer = outer->next) {
    for (Node<T>* inner = outer->next; inner != nullptr; inner = inner->next) {
      if (outer->data == inner->data) {
        return false;
      }
    }
  }
  return true;
}

/////////////////////////////////////////////////////////////////////////////////////////////
//                                Test Cases //
/////////////////////////////////////////////////////////////////////////////////////////////
TEST_CASE("Contains helper works for empty and populated lists",
          "[helpers][contains]") {
  SinglyLinkedList<int> list;
  REQUIRE_FALSE(list.Contains(10));

  PushBackAll(list, {4, 9, 4, 11});
  REQUIRE(list.Contains(4));
  REQUIRE(list.Contains(9));
  REQUIRE_FALSE(list.Contains(7));
  REQUIRE(IsTailValid(list));
}

TEST_CASE("DetachNodeAfter updates head/tail correctly",
          "[helpers][detach][head-tail]") {
  SECTION("Detach head from multi-node list") {
    SinglyLinkedList<int> list;
    PushBackAll(list, {1, 2, 3});

    Node<int>* detached = list.DetachNodeAfter(nullptr);
    REQUIRE(detached != nullptr);
    REQUIRE(detached->data == 1);
    REQUIRE(detached->next == nullptr);
    REQUIRE(ToVector(list) == std::vector<int>{2, 3});
    REQUIRE(list.head_->data == 2);
    REQUIRE(list.tail_->data == 3);
    REQUIRE(IsTailValid(list));

    delete detached;
  }

  SECTION("Detach tail via previous node") {
    SinglyLinkedList<int> list;
    PushBackAll(list, {5, 6, 7});
    Node<int>* prev = list.head_->next;  // node containing 6

    Node<int>* detached = list.DetachNodeAfter(prev);
    REQUIRE(detached != nullptr);
    REQUIRE(detached->data == 7);
    REQUIRE(ToVector(list) == std::vector<int>{5, 6});
    REQUIRE(list.tail_ == prev);
    REQUIRE(list.tail_->next == nullptr);
    REQUIRE(IsTailValid(list));

    delete detached;
  }

  SECTION("Empty/no-op cases") {
    SinglyLinkedList<int> empty_list;
    REQUIRE(empty_list.DetachNodeAfter(nullptr) == nullptr);
    REQUIRE(empty_list.head_ == nullptr);
    REQUIRE(empty_list.tail_ == nullptr);

    SinglyLinkedList<int> one_node;
    PushBackAll(one_node, {42});
    REQUIRE(one_node.DetachNodeAfter(one_node.head_) == nullptr);
    REQUIRE(ToVector(one_node) == std::vector<int>{42});
    REQUIRE(IsTailValid(one_node));
  }
}

TEST_CASE("AppendExistingNode updates head/tail correctly",
          "[helpers][append][head-tail]") {
  SECTION("Append into empty list") {
    SinglyLinkedList<int> list;
    Node<int>* node = new Node<int>(10);

    list.AppendExistingNode(node);
    REQUIRE(list.head_ == node);
    REQUIRE(list.tail_ == node);
    REQUIRE(list.tail_->next == nullptr);
    REQUIRE(ToVector(list) == std::vector<int>{10});
    REQUIRE(IsTailValid(list));
  }

  SECTION("Append into non-empty list") {
    SinglyLinkedList<int> list;
    PushBackAll(list, {1, 2});
    Node<int>* node = new Node<int>(3);

    list.AppendExistingNode(node);
    REQUIRE(ToVector(list) == std::vector<int>{1, 2, 3});
    REQUIRE(list.tail_ == node);
    REQUIRE(list.tail_->next == nullptr);
    REQUIRE(IsTailValid(list));
  }
}

TEST_CASE("DeleteNodeAfter updates head/tail correctly",
          "[helpers][delete][head-tail]") {
  SECTION("Delete head from multi-node list") {
    SinglyLinkedList<int> list;
    PushBackAll(list, {8, 9, 10});

    list.DeleteNodeAfter(nullptr);
    REQUIRE(ToVector(list) == std::vector<int>{9, 10});
    REQUIRE(list.head_->data == 9);
    REQUIRE(list.tail_->data == 10);
    REQUIRE(IsTailValid(list));
  }

  SECTION("Delete tail using previous node") {
    SinglyLinkedList<int> list;
    PushBackAll(list, {8, 9, 10});
    Node<int>* prev = list.head_->next;  // node containing 9

    list.DeleteNodeAfter(prev);
    REQUIRE(ToVector(list) == std::vector<int>{8, 9});
    REQUIRE(list.tail_ == prev);
    REQUIRE(list.tail_->next == nullptr);
    REQUIRE(IsTailValid(list));
  }

  SECTION("Delete only node makes list empty") {
    SinglyLinkedList<int> list;
    PushBackAll(list, {99});

    list.DeleteNodeAfter(nullptr);
    REQUIRE(list.head_ == nullptr);
    REQUIRE(list.tail_ == nullptr);
    REQUIRE(ToVector(list).empty());
  }

  SECTION("No-op cases remain valid") {
    SinglyLinkedList<int> list;
    list.DeleteNodeAfter(nullptr);
    REQUIRE(list.head_ == nullptr);
    REQUIRE(list.tail_ == nullptr);

    PushBackAll(list, {1});
    list.DeleteNodeAfter(list.head_);
    REQUIRE(ToVector(list) == std::vector<int>{1});
    REQUIRE(IsTailValid(list));
  }
}

TEST_CASE("RemoveDuplicates removes value duplicates and keeps tail valid",
          "[helpers][remove-duplicates][head-tail]") {
  SECTION("Duplicate-heavy list") {
    SinglyLinkedList<int> list;
    PushBackAll(list, {1, 2, 1, 3, 2, 3, 4, 4});

    list.RemoveDuplicates();
    REQUIRE(HasDistinctValues(list));
    REQUIRE(ToVector(list) == std::vector<int>{1, 2, 3, 4});
    REQUIRE(list.tail_ != nullptr);
    REQUIRE(list.tail_->data == 4);
    REQUIRE(IsTailValid(list));
  }

  SECTION("Empty list") {
    SinglyLinkedList<int> list;
    list.RemoveDuplicates();
    REQUIRE(list.head_ == nullptr);
    REQUIRE(list.tail_ == nullptr);
    REQUIRE(IsTailValid(list));
  }
}

TEST_CASE("MergeDistinct produces distinct values after execution",
          "[merge][distinct]") {
  SinglyLinkedList<int> list1;
  SinglyLinkedList<int> list2;
  PushBackAll(list1, {1, 1, 2});
  PushBackAll(list2, {2, 2, 3, 3, 1, 4, 4});

  list1.MergeDistinct(list2);

  REQUIRE(HasDistinctValues(list1));
  REQUIRE(list1.Contains(1));
  REQUIRE(list1.Contains(2));
  REQUIRE(list1.Contains(3));
  REQUIRE(list1.Contains(4));
  REQUIRE(IsTailValid(list1));
  REQUIRE(IsTailValid(list2));
}

TEST_CASE("IntersectDistinct produces distinct intersection values",
          "[intersect][distinct]") {
  SinglyLinkedList<int> list1;
  SinglyLinkedList<int> list2;
  PushBackAll(list1, {1, 2, 2, 3, 4, 4});
  PushBackAll(list2, {2, 4, 4, 5});

  list1.IntersectDistinct(list2);

  REQUIRE(HasDistinctValues(list1));
  REQUIRE(ToVector(list1) == std::vector<int>{2, 4});
  REQUIRE(IsTailValid(list1));
  REQUIRE(IsTailValid(list2));
}

TEST_CASE("Empty-list behavior for merge/intersect and helper operations",
          "[empty]") {
  SECTION("MergeDistinct with both lists empty") {
    SinglyLinkedList<int> list1;
    SinglyLinkedList<int> list2;

    list1.MergeDistinct(list2);
    REQUIRE(list1.head_ == nullptr);
    REQUIRE(list1.tail_ == nullptr);
    REQUIRE(list2.head_ == nullptr);
    REQUIRE(list2.tail_ == nullptr);
  }

  SECTION("MergeDistinct with empty list1 and populated distinct list2") {
    SinglyLinkedList<int> list1;
    SinglyLinkedList<int> list2;
    PushBackAll(list2, {7, 8});

    list1.MergeDistinct(list2);
    REQUIRE(ToVector(list1) == std::vector<int>{7, 8});
    REQUIRE(list2.head_ == nullptr);
    REQUIRE(list2.tail_ == nullptr);
    REQUIRE(IsTailValid(list1));
    REQUIRE(IsTailValid(list2));
  }

  SECTION("MergeDistinct with populated list1 and empty list2") {
    SinglyLinkedList<int> list1;
    SinglyLinkedList<int> list2;
    PushBackAll(list1, {3, 5});

    list1.MergeDistinct(list2);
    REQUIRE(ToVector(list1) == std::vector<int>{3, 5});
    REQUIRE(list2.head_ == nullptr);
    REQUIRE(list2.tail_ == nullptr);
    REQUIRE(IsTailValid(list1));
    REQUIRE(IsTailValid(list2));
  }

  SECTION("IntersectDistinct with both lists empty") {
    SinglyLinkedList<int> list1;
    SinglyLinkedList<int> list2;

    list1.IntersectDistinct(list2);
    REQUIRE(list1.head_ == nullptr);
    REQUIRE(list1.tail_ == nullptr);
  }

  SECTION("IntersectDistinct with non-empty list1 and empty list2") {
    SinglyLinkedList<int> list1;
    SinglyLinkedList<int> list2;
    PushBackAll(list1, {1, 2, 3});

    list1.IntersectDistinct(list2);
    REQUIRE(list1.head_ == nullptr);
    REQUIRE(list1.tail_ == nullptr);
  }

  SECTION("IntersectDistinct with empty list1 and non-empty list2") {
    SinglyLinkedList<int> list1;
    SinglyLinkedList<int> list2;
    PushBackAll(list2, {1, 2, 3});

    list1.IntersectDistinct(list2);
    REQUIRE(list1.head_ == nullptr);
    REQUIRE(list1.tail_ == nullptr);
    REQUIRE(IsTailValid(list2));
  }

  SECTION("Empty helper calls are safe") {
    SinglyLinkedList<int> list;
    REQUIRE_FALSE(list.Contains(100));
    REQUIRE(list.DetachNodeAfter(nullptr) == nullptr);
    list.DeleteNodeAfter(nullptr);
    list.RemoveDuplicates();
    REQUIRE(list.head_ == nullptr);
    REQUIRE(list.tail_ == nullptr);
  }
}

/////////////////////////////////////////////////////////////////////////////////////////////
