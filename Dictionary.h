#pragma once
#include <iostream>
#include <string>
using namespace std;

struct WordCard {
  string foreign;
  string translation;
};

const int MAX_SIZE = 100;

class Dictionary {
private:
  string name;
  WordCard cards[MAX_SIZE];
  int count;

  bool exists(const string &word) const;

public:
  Dictionary(const string &n = "NoName");
  Dictionary(const Dictionary &other);

  void init(const string &n); // викликає setName
  void setName(const string &n);
  string getName() const;

  void set(const WordCard &wc);         // додати картку
  string get(const string &word) const; // знайти переклад

  void read();             // вводить слово і викликає set
  string toString() const; // перетворення у рядок
  void display() const;    // викликає toString

  // Оператори
  string operator[](const string &word) const;
  friend Dictionary operator+(const Dictionary &d1, const Dictionary &d2);
  friend Dictionary operator*(const Dictionary &d1, const Dictionary &d2);
  friend Dictionary operator-(const Dictionary &d1, const Dictionary &d2);

  friend ostream &operator<<(ostream &os, const Dictionary &d);
};
