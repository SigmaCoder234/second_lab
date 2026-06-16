#include <iostream>
#include <cmath>

#include "src/ArraySequence.h"
#include "src/DynamicArray.h"
#include "src/LinkedList.h"
#include "src/ListSequence.h"
#include "src/Sequence.h"

#include "src/ImmutableArraySequence.h"
#include "src/ImmutableListSequence.h"
#include "src/MutableArraySequence.h"
#include "src/MutableListSequence.h"
#include "src/SequencePrint.h"

template <typename T>
T ReadValue() {
  T value;
  while (true) {
    if (std::cin >> value)
      return value;

    std::cout << "Invalid input. Try again: ";
    std::cin.clear();
    std::cin.ignore(10000, '\n');
  }
}

int ReadInt() {
  return ReadValue<int>();
}

int MultiplyBy2(const int &x) { return x * 2; }
double MultiplyBy2(const double &x) { return x * 2.0; }
std::string MultiplyBy2(const std::string &x) { return x + x; }

bool IsEven(const int &x) { return x % 2 == 0; }
bool IsEven(const double &x) { return std::fmod(x, 2.0) == 0; }
bool IsEven(const std::string &x) { return x.length() % 2 == 0; }

int Sum(const int &a, const int &b) { return a + b; }
double Sum(const double &a, const double &b) { return a + b; }
std::string Sum(const std::string &a, const std::string &b) { return a + b; }

void PrintSequenceMenuText() {
  std::cout << "\n===== OPERATIONS =====\n";
  std::cout << "1  Append\n";
  std::cout << "2  Prepend\n";
  std::cout << "3  InsertAt\n";
  std::cout << "4  RemoveAt\n";
  std::cout << "5  Get\n";
  std::cout << "6  GetFirst\n";
  std::cout << "7  GetLast\n";
  std::cout << "8  Length (GetCount)\n";
  std::cout << "9  Subsequence\n";
  std::cout << "10 Concat\n";
  std::cout << "11 Map (*2)\n";
  std::cout << "12 Where (even)\n";
  std::cout << "13 Reduce (sum)\n";
  std::cout << "14 Print\n";
  std::cout << "15 Print original sequence (Immutable)\n";
  std::cout << "0  Back\n";
  std::cout << "Choose operation: ";
}

void PrintMainMenuText() {
  std::cout << "\n===== MAIN MENU =====\n";
  std::cout << "1. Create ArraySequence\n";
  std::cout << "2. Create ListSequence\n";
  std::cout << "3. Run Unit Tests (Google Test)\n";
  std::cout << "0. Exit\n";
  std::cout << "Choice: ";
}

template <typename T>
void SequenceMenu(Sequence<T> *seq) {
  int choice = -1;
  Sequence<T> *originalSeq = nullptr;

  while (choice != 0) {
    PrintSequenceMenuText();
    choice = ReadInt();

    switch (choice) {
    case 1: {
      std::cout << "Enter value: ";
      T value = ReadValue<T>();
      Sequence<T> *newSeq = seq->Append(value);
      if (newSeq != seq) {
        delete seq;
        seq = newSeq;
      }
      break;
    }
    case 2: {
      std::cout << "Enter value: ";
      T value = ReadValue<T>();
      Sequence<T> *newSeq = seq->Prepend(value);
      if (newSeq != seq) {
        delete seq;
        seq = newSeq;
      }
      break;
    }
    case 3: {
      std::cout << "Enter value: ";
      T value = ReadValue<T>();
      std::cout << "Enter index: ";
      int index = ReadInt();
      try {
        Sequence<T> *newSeq = seq->InsertAt(value, index);
        if (newSeq != seq) {
          delete seq;
          seq = newSeq;
        }
      } catch (...) {
        std::cout << "Invalid index\n";
      }
      break;
    }
    case 4: {
      std::cout << "Enter index: ";
      int index = ReadInt();
      try {
        Sequence<T> *newSeq = seq->RemoveAt(index);
        if (newSeq != seq) {
          delete seq;
          seq = newSeq;
        }
      } catch (...) {
        std::cout << "Invalid index\n";
      }
      break;
    }
    case 5: {
      std::cout << "Enter index: ";
      int index = ReadInt();
      try {
        std::cout << "Value: " << seq->Get(index) << "\n";
      } catch (...) {
        std::cout << "Invalid index\n";
      }
      break;
    }
    case 6: {
      try {
        std::cout << "First element: " << seq->GetFirst() << "\n";
      } catch (...) {
        std::cout << "Sequence is empty\n";
      }
      break;
    }
    case 7: {
      try {
        std::cout << "Last element: " << seq->GetLast() << "\n";
      } catch (...) {
        std::cout << "Sequence is empty\n";
      }
      break;
    }
    case 8: {
      std::cout << "Length: " << seq->GetCount() << "\n";
      break;
    }
    case 9: {
      std::cout << "Enter start index: ";
      int l = ReadInt();
      std::cout << "Enter end index: ";
      int r = ReadInt();
      try {
        Sequence<T> *sub = seq->GetSubSequence(l, r);
        std::cout << "Subsequence: " << *sub << "\n";
        delete sub;
      } catch (...) {
        std::cout << "Invalid indices\n";
      }
      break;
    }
    case 10: {
      std::cout << "Enter number of elements to concat: ";
      int n = ReadInt();
      Sequence<T> *other = new MutableArraySequence<T>();
      std::cout << "Enter elements:\n";
      for (int i = 0; i < n; i++) {
        T x = ReadValue<T>();
        other->Append(x);
      }
      Sequence<T> *result = seq->Concat(*other);
      if (result != seq) {
        if (!originalSeq) {
            originalSeq = seq;
        } else {
            delete seq;
        }
      }
      delete other;
      seq = result;
      break;
    }
    case 11: {
      std::cout << "Applying map (MultiplyBy2)...\n";
      Sequence<T> *result = seq->Map(MultiplyBy2);
      if (result != seq) {
        if (!originalSeq) {
            originalSeq = seq;
        } else {
            delete seq;
        }
      }
      seq = result;
      break;
    }
    case 12: {
      std::cout << "Filtering (IsEven)...\n";
      Sequence<T> *result = seq->Where(IsEven);
      if (result != seq) {
        if (!originalSeq) {
            originalSeq = seq;
        } else {
            delete seq;
        }
      }
      seq = result;
      break;
    }
    case 13: {
      T result = seq->Reduce(Sum, T());
      std::cout << "Reduce result: " << result << "\n";
      break;
    }
    case 14: {
      std::cout << "Sequence: " << *seq << "\n";
      break;
    }
    case 15: {
      if (dynamic_cast<MutableArraySequence<T>*>(seq) || dynamic_cast<MutableListSequence<T>*>(seq)) {
          std::cout << "Wrong command\n";
      } else {
          if (originalSeq) {
              std::cout << "Original Sequence: " << *originalSeq << "\n";
          } else {
              std::cout << "Original Sequence: " << *seq << "\n";
          }
      }
      break;
    }
    case 0: {
      break; // Выход из SequenceMenu
    }
    default: {
      std::cout << "Invalid operation!\n";
      break;
    }
    }
  }

  delete seq;
  if (originalSeq) {
      delete originalSeq;
  }
}

template <typename T>
Sequence<T> *CreateArraySequence() {
  std::cout << "\nArraySequence type:\n";
  std::cout << "1. Mutable\n";
  std::cout << "2. Immutable\n";
  std::cout << "Choice: ";

  int type = ReadInt();
  if (type == 1)
    return new MutableArraySequence<T>();
  else
    return new ImmutableArraySequence<T>();
}

template <typename T>
Sequence<T> *CreateListSequence() {
  std::cout << "\nListSequence type:\n";
  std::cout << "1. Mutable\n";
  std::cout << "2. Immutable\n";
  std::cout << "Choice: ";

  int type = ReadInt();
  if (type == 1)
    return new MutableListSequence<T>();
  else
    return new ImmutableListSequence<T>();
}

void RunTests() {
  std::cout << "\n============= GTEST UNIT TESTS ==========\n";
  int gtest_result = std::system(".\\build\\run_tests.exe");
  if (gtest_result != 0) {
      gtest_result = std::system("run_tests.exe");
  }
  std::cout << "\n============= ALL TESTS ENDED =============\n";
}

int main() {
  int choice = -1;

  while (choice != 0) {
    PrintMainMenuText();
    choice = ReadInt();

    switch (choice) {
    case 1: {
      std::cout << "Data type:\n1. int\n2. string\n3. double\nChoice: ";
      int dt = ReadInt();
      if (dt == 1) {
          Sequence<int> *seq = CreateArraySequence<int>();
          SequenceMenu(seq);
      } else if (dt == 2) {
          Sequence<std::string> *seq = CreateArraySequence<std::string>();
          SequenceMenu(seq);
      } else {
          Sequence<double> *seq = CreateArraySequence<double>();
          SequenceMenu(seq);
      }
      break;
    }
    case 2: {
      std::cout << "Data type:\n1. int\n2. string\n3. double\nChoice: ";
      int dt = ReadInt();
      if (dt == 1) {
          Sequence<int> *seq = CreateListSequence<int>();
          SequenceMenu(seq);
      } else if (dt == 2) {
          Sequence<std::string> *seq = CreateListSequence<std::string>();
          SequenceMenu(seq);
      } else {
          Sequence<double> *seq = CreateListSequence<double>();
          SequenceMenu(seq);
      }
      break;
    }
    case 3: {
      RunTests();
      break;
    }
    case 0: {
      std::cout << "Exiting...\n";
      break;
    }
    default: {
      std::cout << "Invalid choice!\n";
      break;
    }
    }
  }

  return 0;
}