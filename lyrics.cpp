#include "include/lyrics.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

string cleanToken(const string& token) {
  int alpha = 0;
  for (int i = 0; i < token.length(); i++) {
    if (isalpha(token[i])) {
      alpha++;
    }
  }
  
  if (alpha == 0)
    return "";

  int first_letter = 0;
  for (int i = 0; i < token.length(); i++) {
    if (token[i] == '+' || token[i] == '-' || !ispunct(token[i])) {
      first_letter = i;
      break;
    }
  }

  int last_letter = token.length() - 1;
  for (int i = token.length() - 1; i >= 0; i--) {
    if (!ispunct(token[i])) {
      last_letter = i;
      break;
    }
  }

  string cleaned_token;
  if (last_letter <= first_letter) {
    cleaned_token = token.substr(first_letter);
  } else {
    cleaned_token = token.substr(first_letter, last_letter - first_letter + 1);
  }

  for (char& letter : cleaned_token) {
    letter = tolower(letter);
  }

  return cleaned_token;
}

set<string> gatherTokens(const string& text) {
  set<string> tokens;
  istringstream stream(text);
  string word;
  while (stream >> word) {
    string token = cleanToken(word);
    if (token != "") {
      tokens.insert(token);
    }
  }

  return tokens;
}

int buildIndices(const string& filename,
                 map<string, set<string>>& inverted_index,
                 map<string, string>& artist_index) {
  fstream file(filename);

  if (!file.is_open()) {
    cout << "Invalid filename." << endl;
    return 0;
  }

  string line;
  string song_lines[3];
  int index = 0;
  const int SONG = 0;
  const int ARTIST = 1;
  const int LYRICS = 2;

  while (getline(file, line)) {
    /*
    SONG NAME
    ARTIST NAME
    LYRICS
    */
    song_lines[index % 3] = line;
    index++;

    if (index % 3 == 0 && index != 0) {
      // Mapping tokens to songs that token shows up in
      set<string> lyrics_tokens = gatherTokens(song_lines[LYRICS]);
      for (const string& token : lyrics_tokens) {
        inverted_index[token].insert(song_lines[SONG]);
      }
      
      // Maps songs to the artists that sang them
      artist_index.insert({song_lines[SONG], song_lines[ARTIST]});
    }
  }

  return index / 3;
}

set<string> findQueryMatches(const map<string, set<string>>& index,
                             const string& sentence) {
  vector<string> sentence_tokens;
  istringstream stream(sentence);
  string word;
  while (stream >> word) {
    sentence_tokens.push_back(cleanToken(word));
  }

  set<string> matches;
  for (const string& prefixed_token : sentence_tokens) {
    string main_token = prefixed_token;
    if (prefixed_token.at(0) == '+' || prefixed_token.at(0) == '-') {
      main_token = prefixed_token.substr(1);
    }
    
    set<string> current_matches(matches);
    matches.clear();
    
    set<string> songs{};

    if (index.count(main_token)) {
      songs = index.at(main_token);
    }
    
    if (prefixed_token[0] == '+') {
      // Keeps only the elements found here
      set_intersection(
        current_matches.begin(), current_matches.end(),
        songs.begin(), songs.end(),
        inserter(matches, matches.begin())
      );
    } else if (prefixed_token[0] == '-') {
      // Removes elements from matches from the songs set
      set_difference(
        current_matches.begin(), current_matches.end(),
        songs.begin(), songs.end(),
        inserter(matches, matches.begin())
      );
    } else {
      // Puts all elements into matches
      set_union(
        current_matches.begin(), current_matches.end(),
        songs.begin(), songs.end(),
        inserter(matches, matches.begin())
      );
    }
  }

  return matches;
}

void searchEngine(const string& filename) {
  
  map<string, string> artist_index;
  map<string, set<string>> inverted_index;
  int processed_songs = buildIndices(filename, inverted_index, artist_index);

  set<string> artists;
  for (const auto& [song, artist] : artist_index) {
    artists.insert(artist);
  }
  
  cout << "Stand by while building indices...\n";
  cout << "Indexed " << processed_songs << " songs containing " << inverted_index.size()
  << " unique terms and " << artists.size() << " artists." << endl;

  string query;
  do {
    cout << "Enter query sentence (press enter to quit): ";
    getline(cin, query);

    if (query == "") {
      cout << "Thank you for searching our Lyrics DB!" << endl;
      break;
    }

    set<string> matching_songs = findQueryMatches(inverted_index, query);
    cout << "Found " << matching_songs.size() << " matching songs" << endl;
    for (const string& song : matching_songs) {
      cout << song << " by " << artist_index[song] << endl;
    }
  } while (query != "");

}
