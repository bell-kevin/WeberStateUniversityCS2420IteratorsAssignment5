//Copyright 2023, Bradley Peterson, Weber State University, All rights reserved.

#include <iostream>
#include <map>
#include <algorithm>
#include <list>
#include <sstream>
#include <memory>
#include <string>
#include <vector>

template <typename T> class DoublyLinkedList;

using std::cin;
using std::cout;
using std::endl;
using std::list;
using std::string;
using std::stringstream;
using std::iter_swap;
using std::vector;


//******************
//The Node class
//******************
template <typename T>
class Node {
public:
  T data{};
  Node<T>* prev{ nullptr };
  Node<T>* next{ nullptr };
};

//******************
//The Iterator class
//******************
template <typename T>
class Iterator {
  friend class DoublyLinkedList<T>;
public:
  using iterator_category = std::bidirectional_iterator_tag;
  using value_type = T;
  using difference_type = int;
  using pointer = T*;
  using reference = T&;

  // TODO: Implement the following:
  //operator*
  T& operator*() const {
    return node->data;
  }

  //operator++ prefix  ends with return *this;
  Iterator<T>& operator++() {
    if (pastTheEnd) {
      return *this;
    }
    if (node->next) {
      node = node->next;
    } else {
      pastTheEnd = true;
    }
    return *this;
  }

  //operator++ postfix  starts with auto temp = *this;  advances the "this"...;   return temp;
  Iterator<T> operator++(int) {
    Iterator<T> temp = *this;
    ++(*this);
    return temp;
  }

  //operator-- prefix
   Iterator<T>& operator--() {
    if (pastTheEnd) {
      pastTheEnd = false;
    } else if (node->prev) {
      node = node->prev;
    }
    return *this;
  }

  //operator!=
  bool operator!=(const Iterator<T>& other) const {
    return (pastTheEnd != other.pastTheEnd) || (node != other.node);
  }

  //operator==
bool operator==(const Iterator<T>& other) const {
    return !(*this != other);
  }
private:

  // TODO: supply two data members
  // You need a pointer to a node
  Node<T>* node{ nullptr };
  // You need a boolean pastTheEnd, initialized to false.
  bool pastTheEnd{ false };
};

//***********************************
//The Iterator class methods
//***********************************




//****************************
//The DoublyLinkedList class
//****************************
template <typename T>
class DoublyLinkedList {

public:

  //public members of the DoublyLinkedList class
  DoublyLinkedList() {}
  ~DoublyLinkedList();

  void pushFront(const T&);
  void pushBack(const T&);
  // TODO: Implement a begin() and end() method.  They each return an Iterator<T> object
  Iterator<T> begin();
  Iterator<T> end();
  void assignmentReverse(Iterator<T> begin, Iterator<T> end);

protected:

  Node<T>* first{ nullptr };
  Node<T>* last{ nullptr };

};

template <typename T>// destructor
DoublyLinkedList<T>::~DoublyLinkedList() {
  Node<T>* temp = this->first;

  while (first) {
    first = first->next;
    delete temp;
    temp = first;
  }
}

template <typename T>
void DoublyLinkedList<T>::pushFront(const T& item) {
  Node<T>* temp = new Node<T>();

  temp->data = item;
  if (!first) {
    // Scenario: List is empty
    last = temp;
  }
  else {
    first->prev = temp;
    temp->next = first;
  }
  first = temp;
}

template <typename T>
void DoublyLinkedList<T>::pushBack(const T& item) {
  Node<T>* temp = new Node<T>();

  temp->data = item;
  if (!first) {
    // Scenario: List is empty
    first = temp;
  }
  else {
    last->next = temp;
    temp->prev = last;
  }
  last = temp;
}



//Copyright 2023, Bradley Peterson, Weber State University, All rights reserved. 
//***********************************
//The DoublyLinkedList class methods
//***********************************
// TODO: implement the  the definitions for the begin() and end() methods.  They each return an Iterator<T> object
template <typename T>
Iterator<T> DoublyLinkedList<T>::begin() {
  Iterator<T> it;
  it.pastTheEnd = (first == nullptr);
  it.node = first;
  return it;
}

template <typename T>
Iterator<T> DoublyLinkedList<T>::end() {
  Iterator<T> it;
  it.pastTheEnd = true;
  it.node = last;
  return it;
}


//***********************************
// TODO: complete the assignmentReverse function.
// Note that begin and end here are are iterators (The T is just saying it can be any kind of iterator).
// Your tools are ***ONLY**: ++, --, !=, ==, *,
// For example, these three lines do a swap:
 // auto temp = *end;
 // *end = *begin;
 // *begin = temp;
 // Also, this comes in handy : iter_swap(begin, end);  //Swaps the values pointed at by two iterators.  
template <typename T>
void assignmentReverse(T begin, T end) {
if (begin == end || std::next(begin) == end) {
    return; // Nothing to reverse
  }
  
  end = std::prev(end); // Adjust end iterator to point to the last element

  while (begin != end && std::next(begin) != end) {
    std::iter_swap(begin, end); // Swap the elements pointed to by iterators
    ++begin;
  --end;  // Get the container off its past-the-end state so its "pointing" at the last value in the container.  
}
}
