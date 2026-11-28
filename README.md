# LyricsDB

# Introduction
This is the second project created for CS 251 (Data Structures). The goal of this project was to load a database of songs with its corresponding lyrics and artist. In the end, it allows the user to run the program and search for songs that include or exclude certain words.

# Implementation and Testing
To start out with, our professors gave us a zip folder containing the necessary files we need to start out with and a document outlining the code and tests we needed to write with a deadline of around three weeks. The first challenge was this is the first time I had to write tests for my own code which needed to pass the tests on Gradescope. It was definitely challenging and awkward to use at first but it also helped greatly knowing exactly how the tests were implemented and it caught a variety of bugs otherwise.

# Usage
To use this application, you can run the command "make run_lyrics" which runs the main executable to start searching whatever file you want. In the data folder, there are only four files to choose from but feel free to add your own that follows the format of SONG NAME, ARTIST, and LYRICS all on new lines. Once you picked a file, the program will continue to prompt you for a "query" until you hit enter to exit.

# Query
A query must have at least 1 word with no modifier and there is no leading or trailing spaces. A query with the word "happy" for example will search for all songs listed in the file that has the word "happy" in its lyrics. Modifiers provide additional functionality by allowing you to specifically include or exclude words. Capitalization does not matter but avoid punctuation expect for modifiers and use spaces to separate words.

# Modifiers
- A word with a minus in front of it (i.e. "-sad") will exclude all songs with the word "sad" in its lyrics.
- A word with a plus in front of it (i.e. "+sad") will search for songs that contains both "sad" and the other words preceding in the query.
- Multiple words will have the affect of the program searching for songs with any of the inputted words.

# Examples:
- "day"
  - Outputs all songs containing the term "day"
- "day time"
  - Meaning "day" OR "time" 
  - Outputs songs that contain either "day" OR "time" OR both
- "day +night"
  - Meaning day AND night
  - Outputs songs that contain both "day" AND "night"
- "joy -sorrow"
  - Meaning "joy" WITHOUT "sorrow"
  - Outputs songs that contain "joy" but do not contain "sorrow"
- "love -joy night +bad"
  - Meaning love WITHOUT heart OR night AND bad
  - Outputs songs that match
  - ((("love" without "heart") or "night") and "bad")

# Output:
Song Name by Artist

<img width="851" height="260" alt="Screenshot 2026-11-28 131622" src="https://github.com/user-attachments/assets/cc092a4a-1de9-442b-97d3-e8ab1909bf76" />
