#ifndef SINGLY_LINKED_LIST_HPP
#define SINGLY_LINKED_LIST_HPP

#include "node.hpp"

/**
 * Any type used to instantiate your class template will implement the
 * comparison operators (==, !=, <, >, <=, >=).
 * You must define these operators if you choose to instantiate this class with
 * a custom type.
 */
template <typename T>
class SinglyLinkedList {
public:
  SinglyLinkedList() = default;
  ~SinglyLinkedList();

  void PushBack(const T& value);
  T PopFront();

  /**
   * @brief Merges distinct values from `list2` into `*this` by moving existing
   * nodes from `list2`.
   *
   * Distinctness is value-based, i.e. two nodes are considered duplicates when
   * their `data` values are the same.
   *
   * @param list2 Source list whose nodes may be moved into `*this`.
   * @post `*this` is modified in place. Nodes moved from `list2` are reused;
   * this method must not allocate new nodes.
   * @post Nodes in `list2` whose values already exist in `*this` remain in
   * `list2`.
   */
  void MergeDistinct(SinglyLinkedList<T>& list2);

  /**
   * @brief Rewrites `*this` to the value-distinct intersection of `*this` and
   * `list2`.
   *
   * Distinctness is value-based: each value appears at most once in final
   * `*this`, determined with `operator==`.
   *
   * @param list2 Read-only comparison list used to determine membership in the
   * intersection.
   * @post `*this` is modified in place and contains only values also present in
   * `list2`.
   * @post `list2` is not modified.
   * @post This method must not allocate new nodes; removed nodes from `*this`
   * are deleted.
   */
  void IntersectDistinct(const SinglyLinkedList<T>& list2);

private:
  /**
   * @brief Returns whether `value` exists in this list.
   * @param value Value to search for.
   * @return `true` if any node in `*this` has `data == value`, otherwise
   * `false`.
   */
  bool Contains(const T& value) const;

  /**
   * @brief Detaches and returns the node after `prev`.
   *
   * If `prev == nullptr`, detaches the current head node.
   *
   * @param prev Node before the node to detach, or `nullptr` for head.
   * @return Detached node pointer, or `nullptr` if no node can be detached.
   */
  Node<T>* DetachNodeAfter(Node<T>* prev);

  /**
   * @brief Appends an already-allocated, detached node to the end of this list.
   *
   * Note: This is different from PushBack() because this method
   * does NOT allocate any memory.
   *
   * @param node Non-null node that is not currently linked in any list.
   * @post `node` becomes the new tail of this list.
   */
  void AppendExistingNode(Node<T>* node);

  /**
   * @brief Deletes the node after `prev`.
   *
   * If `prev == nullptr`, deletes the current head node.
   *
   * @param prev Node before the node to delete, or `nullptr` for head.
   * @post The targeted node is removed and deallocated if it exists.
   * @post Each value appears at most once in this list.
   */
  void DeleteNodeAfter(Node<T>* prev);

  /**
   * @brief Removes duplicate values from this list in place.
   *
   * Distinctness is value-based (`operator==` on `T`).
   *
   * @post Each value appears at most once in this list.
   */
  void RemoveDuplicates();

  Node<T>* head_ = nullptr;
  Node<T>* tail_ = nullptr;
};

/**
 * You should NOT need to modify the code below.
 * This is used for testing purposes, inadvertent modification may leads to test
 * failures.
 */

// Provided: destructor (deletes every node in the list)
template <typename T>
SinglyLinkedList<T>::~SinglyLinkedList() {
  Node<T>* current = head_;
  while (current != nullptr) {
    Node<T>* next = current->next;
    delete current;
    current = next;
  }
  head_ = nullptr;
  tail_ = nullptr;
}

// Provided: pushback (adds a new node at the end of the list)
template <typename T>
void SinglyLinkedList<T>::PushBack(const T& value) {
  Node<T>* curr = head_;

  Node<T>* to_insert = new Node<T>(value);
  to_insert->next = nullptr;

  if (curr == nullptr) {
    head_ = tail_ = to_insert;
  } else {
    tail_->next = to_insert;
    tail_ = to_insert;
  }
}

// Provided: popfront (removes node at the front of the list)
template <typename T>
T SinglyLinkedList<T>::PopFront() {
  T to_return = T();

  if (head_ != nullptr) {
    Node<T>* next = head_->next;
    to_return = head_->data;

    delete head_;
    head_ = next;

    if (head_ == nullptr) {
      tail_ = nullptr;
    }
  }

  return to_return;
}

#endif
