#include "Dictionary.h"
#include <gtest/gtest.h>

TEST(DictionaryTest, InitAndGetName) {
  Dictionary d;
  d.init("TestDict");
  EXPECT_EQ(d.getName(), "TestDict");
}

TEST(DictionaryTest, AddCard) {
  Dictionary d("Dict");
  d.set({"apple", "яблуко"});
  EXPECT_EQ(d.get("apple"), "яблуко");
}

TEST(DictionaryTest, NoDuplicates) {
  Dictionary d("Dict");
  d.set({"apple", "яблуко"});
  d.set({"apple", "яблуко"});
  EXPECT_EQ(d.get("apple"), "яблуко");

  Dictionary d2("Dict");
  d2.set({"book", "книга"});
  d2.set({"dog", "собака"});
  EXPECT_EQ(d2["book"], "книга");
  EXPECT_EQ(d2["dog"], "собака");
}

TEST(DictionaryTest, NotFound) {
  Dictionary d("Dict");
  d.set({"apple", "яблуко"});
  EXPECT_EQ(d.get("dog"), "Not found");
}

TEST(DictionaryTest, OperatorIndex) {
  Dictionary d("Dict");
  d.set({"book", "книга"});
  EXPECT_EQ(d["book"], "книга");
}

TEST(DictionaryTest, Union) {
  Dictionary d1("Dict1");
  d1.set({"apple", "яблуко"});
  Dictionary d2("Dict2");
  d2.set({"book", "книга"});

  Dictionary u = d1 + d2;
  EXPECT_EQ(u.get("apple"), "яблуко");
  EXPECT_EQ(u.get("book"), "книга");
}

TEST(DictionaryTest, Intersection) {
  Dictionary d1("Dict1");
  d1.set({"apple", "яблуко"});
  d1.set({"book", "книга"});
  Dictionary d2("Dict2");
  d2.set({"book", "книга"});
  d2.set({"dog", "собака"});

  Dictionary i = d1 * d2;
  EXPECT_EQ(i.get("book"), "книга");
  EXPECT_EQ(i.get("apple"), "Not found");
}

TEST(DictionaryTest, Difference) {
  Dictionary d1("Dict1");
  d1.set({"apple", "яблуко"});
  d1.set({"book", "книга"});
  Dictionary d2("Dict2");
  d2.set({"book", "книга"});

  Dictionary diff = d1 - d2;
  EXPECT_EQ(diff.get("apple"), "яблуко");
  EXPECT_EQ(diff.get("book"), "Not found");
}
