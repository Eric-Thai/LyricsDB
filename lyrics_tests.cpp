#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "include/lyrics.h"

using namespace std;
using namespace testing;

TEST(CleanToken, PunctBothEnds) {
  ASSERT_THAT(cleanToken("{Hmmm!}"), StrEq("hmmm"));
  ASSERT_THAT(cleanToken("[kardashev]"), StrEq("kardashev"));
}


TEST(CleanToken, PunctMiddle) {
  ASSERT_THAT(cleanToken("{Thats...Something}"), StrEq("thats...something"));
  ASSERT_THAT(cleanToken("What??Wow"), StrEq("what??wow"));
  ASSERT_THAT(cleanToken("$Star*bucks$"), StrEq("star*bucks"));
}


TEST(CleanToken, NumbersAtEnd) {
  ASSERT_THAT(cleanToken("bot123"), StrEq("bot123"));
  ASSERT_THAT(cleanToken("user345"), StrEq("user345"));
}

TEST(CleanToken, OneChar) {
  ASSERT_THAT(cleanToken("a"), StrEq("a"));
  ASSERT_THAT(cleanToken("1"), StrEq(""));
  ASSERT_THAT(cleanToken("!"), StrEq(""));
}

TEST(CleanToken, LotOfPunct) {
  ASSERT_THAT(cleanToken("........Key......."), StrEq("key"));
  ASSERT_THAT(cleanToken("........Wise"), StrEq("wise"));
}

TEST(CleanToken, NonPunctuation) {
  ASSERT_THAT(cleanToken("\"Quote\""), StrEq("quote"));
}

TEST(CleanToken, PunctStartMiddle) {
  ASSERT_THAT(cleanToken("@email.com"), StrEq("email.com"));
  ASSERT_THAT(cleanToken("&reference:separator"), StrEq("reference:separator"));
}

TEST(CleanToken, PunctMiddleEnd) {
  ASSERT_THAT(cleanToken("one=two?"), StrEq("one=two"));
  ASSERT_THAT(cleanToken("one*star!"), StrEq("one*star"));
}

TEST(GatherTokens, LeadingSpaces) {
  string text = "      I come from far off and across.";
  set<string> expected = {"i", "come", "from", "far",
                          "off", "and", "across"};

  EXPECT_THAT(gatherTokens(text), ContainerEq(expected))
      << "text=\"" << text << "\"";
}

TEST(GatherTokens, MultipleSpacesBetween) {
  string text = "Sky-brother,   tell   me, on    your distant star.";
  set<string> expected = {"sky-brother", "tell", "me", "on",
                          "your", "distant", "star"};

  EXPECT_THAT(gatherTokens(text), ContainerEq(expected))
      << "text=\"" << text << "\"";
}


TEST(GatherTokens, TrailingSpaces) {
  string text = "When I returned... You came here from the sunlight      ";
  set<string> expected = {"when", "i", "returned", "you",
                          "came", "here", "from", "the", "sunlight"};

  EXPECT_THAT(gatherTokens(text), ContainerEq(expected))
      << "text=\"" << text << "\"";
}

TEST(BuildIndices, InvalidFileName) {
  map<string, set<string>> studentInvertedIndex;
  map<string, string> studentArtistIndex;
  string filename = "data/nonsense.txt";
  int processed = buildIndices(filename, studentInvertedIndex, studentArtistIndex);
  
  string retTestFeedback =
      "buildIndex(\"" + filename + "\", ...) return value incorrect\n";
  EXPECT_THAT(processed, Eq(0)) << retTestFeedback;
}

TEST(BuildIndices, TinyTxt) {
  string filename = "data/tiny.txt";
  map<string, set<string>> expectedInvertedIndex = {
      {"jingle", {"Jingle bells"}},                     {"bells", {"Jingle bells", "Brother John", "Carol of the bells"}},
      {"all", {"Jingle bells", "Brother John"}},        {"the", {"Jingle bells", "Carol of the bells"}},
      {"way", {"Jingle bells"}},                        {"are", {"Brother John"}},
      {"you", {"Brother John", "Baa baa Black Sheep"}}, {"sleeping", {"Brother John"}},
      {"morning", {"Brother John"}}, {"ringing", {"Brother John"}},
      {"have", {"Baa baa Black Sheep"}}, {"any", {"Baa baa Black Sheep"}},
      {"wool", {"Baa baa Black Sheep"}}, {"yes", {"Baa baa Black Sheep"}},
      {"sir", {"Baa baa Black Sheep"}}, {"three", {"Baa baa Black Sheep"}},
      {"bags", {"Baa baa Black Sheep"}}, {"full", {"Baa baa Black Sheep"}},
      {"hark", {"Carol of the bells"}}, {"how", {"Carol of the bells"}},
      {"sweet", {"Carol of the bells"}}, {"silver", {"Carol of the bells"}},
    };

  map<string, string> expectedArtistIndex = {{"Jingle bells", "James Pierpont"},
                                             {"Brother John", "Unknown"},
                                             {"Baa baa Black Sheep", "Unknown"},
                                             {"Carol of the bells", "Mykola Leontovych"},
                                            };

  map<string, set<string>> studentInvertedIndex;
  map<string, string> studentArtistIndex;
  int studentNumProcesed =
      buildIndices(filename, studentInvertedIndex, studentArtistIndex);

  string invertedIndexTestFeedback =
      "buildIndex(\"" + filename + "\", ...) inverted index incorrect\n";
  EXPECT_THAT(studentInvertedIndex, ContainerEq(expectedInvertedIndex))
      << invertedIndexTestFeedback;

  string artistIndexTestFeedback =
      "buildIndices(\"" + filename + "\", ...) artist index incorrect\n";
  EXPECT_THAT(studentArtistIndex, ContainerEq(expectedArtistIndex))
      << artistIndexTestFeedback;

  string retTestFeedback =
      "buildIndex(\"" + filename + "\", ...) return value incorrect\n";
  EXPECT_THAT(studentNumProcesed, Eq(4)) << retTestFeedback;
}

map<string, set<string>> INDEX = {
    {"you", {"Computer", "Language"}},
    {"can", {"Key"}},
    {"sleep", {"Language"}},
    {"in", {"Language"}},
    {"peace", {"Computer"}},
    {"come", {"Computer", "Drive"}},
    {"to", {"Key"}},
    {"me", {"Language"}},
    {"first", {"Disk"}},
    {"i", {"Language", "Disk", "Drive"}},
    {"know", {"Drive"}},
};

TEST(FindQueryMatches, FirstNotInIndex) {
  set<string> expected;

  expected = {"Computer"};
  EXPECT_THAT(findQueryMatches(INDEX, "fantasy peace"), ContainerEq(expected));

  expected = {};
  EXPECT_THAT(findQueryMatches(INDEX, "rockstar -first +come"), ContainerEq(expected));

  expected = {"Computer"};
  EXPECT_THAT(findQueryMatches(INDEX, "card come -know"), ContainerEq(expected));
}

TEST(FindQueryMatches, MiddleNotInIndex) {
  set<string> expected;

  expected = {"Language"};
  EXPECT_THAT(findQueryMatches(INDEX, "sleep -not me"), ContainerEq(expected));

  expected = {"Computer", "Language", "Disk"};
  EXPECT_THAT(findQueryMatches(INDEX, "you -be first"), ContainerEq(expected));

  expected = {"Drive"};
  EXPECT_THAT(findQueryMatches(INDEX, "i -linux +know"), ContainerEq(expected));

  expected = {"Language"};
  EXPECT_THAT(findQueryMatches(INDEX, "come +with me"), ContainerEq(expected));
  
  expected = {"Drive", "Computer"};
  EXPECT_THAT(findQueryMatches(INDEX, "know everlasting peace"), ContainerEq(expected));
}