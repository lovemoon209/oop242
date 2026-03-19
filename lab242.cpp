#include "Dictionary.h"
#include <iostream>
using namespace std;

int main() {
  Dictionary d1;
  d1.init("English-Ukrainian");

  d1.set({"apple", "яблуко"});
  d1.set({"book", "книга"});

  Dictionary d2("Extra");
  d2.set({"book", "книга"});
  d2.set({"dog", "собака"});

  cout << d1 << endl;
  cout << d2 << endl;

  Dictionary u = d1 + d2;
  Dictionary i = d1 * d2;
  Dictionary diff = d1 - d2;

  cout << "Union:\n" << u << endl;
  cout << "Intersection:\n" << i << endl;
  cout << "Difference:\n" << diff << endl;

  cout << "Find 'apple': " << d1["apple"] << endl;
  cout << "Find 'dog': " << d1["dog"] << endl;

  cout << "Add new word:\n";
  d1.read();

  d1.display();

  return 0;
}
