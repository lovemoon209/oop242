#include "Dictionary.h"

Dictionary::Dictionary(const string &n) : name(n), count(0) {}
Dictionary::Dictionary(const Dictionary &other)
    : name(other.name), count(other.count) {
  for (int i = 0; i < count; i++)
    cards[i] = other.cards[i];
}

bool Dictionary::exists(const string &word) const {
  for (int i = 0; i < count; i++)
    if (cards[i].foreign == word)
      return true;
  return false;
}

void Dictionary::setName(const string &n) { name = n; }
string Dictionary::getName() const { return name; }
void Dictionary::init(const string &n) { setName(n); }

void Dictionary::set(const WordCard &wc) {
  if (count < MAX_SIZE && !exists(wc.foreign)) {
    cards[count++] = wc;
  }
}

string Dictionary::get(const string &word) const {
  for (int i = 0; i < count; i++)
    if (cards[i].foreign == word)
      return cards[i].translation;
  return "Not found";
}

void Dictionary::read() {
  string f, t;
  cout << "Enter foreign word: ";
  cin >> f;
  cout << "Enter translation: ";
  cin >> t;
  set({f, t});
}

string Dictionary::toString() const {
  string s = "Dictionary: " + name + "\n";
  for (int i = 0; i < count; i++)
    s += cards[i].foreign + " - " + cards[i].translation + "\n";
  return s;
}

void Dictionary::display() const { cout << toString(); }

string Dictionary::operator[](const string &word) const { return get(word); }

Dictionary operator+(const Dictionary &d1, const Dictionary &d2) {
  Dictionary res("Union");
  for (int i = 0; i < d1.count; i++)
    res.set(d1.cards[i]);
  for (int i = 0; i < d2.count; i++)
    res.set(d2.cards[i]);
  return res;
}

Dictionary operator*(const Dictionary &d1, const Dictionary &d2) {
  Dictionary res("Intersection");
  for (int i = 0; i < d1.count; i++)
    if (d2.exists(d1.cards[i].foreign))
      res.set(d1.cards[i]);
  return res;
}

Dictionary operator-(const Dictionary &d1, const Dictionary &d2) {
  Dictionary res("Difference");
  for (int i = 0; i < d1.count; i++)
    if (!d2.exists(d1.cards[i].foreign))
      res.set(d1.cards[i]);
  return res;
}

ostream &operator<<(ostream &os, const Dictionary &d) {
  os << d.toString();
  return os;
}
