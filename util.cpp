#include <iostream>
#include <sstream>
#include <cctype>
#include <algorithm>
#include "util.h"

using namespace std;
std::string convToLower(std::string src)
{
    std::transform(src.begin(), src.end(), src.begin(), ::tolower);
    return src;
}

/** Complete the code to convert a string containing a rawWord
    to a set of words based on the criteria given in the assignment **/
std::set<std::string> parseStringToWords(string rawWords)
{
    set<std::string> parsedWords; // instantiate the return set of strings 
    rawWords = convToLower(rawWords); // lowerize the input
    rawWords = trim(rawWords); // trim input
    int len = rawWords.length(); // get length of input to define for loop bounds
    int start = 0; // initialize a start for the first word
    int end; // isntantiate a end index

    for (int i=0; i<len;i++){ 
    // loop the string denoting when whitespace or punctiation is hit. Set end to hit index
    // If the distance from the start to end is 2 or more then a valid word is present
      if(isspace(rawWords[i])||ispunct(rawWords[i])){
          end = i;
          int diff = end -start; // Exclusive bounds so the current whitespace/punctuation is not inlcuded
          if(diff>=2){
            parsedWords.insert(rawWords.substr(start,diff)); // add this section of the string to the output set
          }
          start = i+1; // set new start one past current hit as to not include the whitespace/punctuation
      }
    }
    // edge case - if we went off the string without hiting a delimiter but start indicates that there are valid characters up to the end
    // if the length of the chracters to the end is 2 or more then this is the last word to be added to the output
    int diff = len - start; 
    if(diff>=2){
      parsedWords.insert(rawWords.substr(start,diff));
    }

    return parsedWords;
}

/**************************************************
 * COMPLETED - You may use the following functions
 **************************************************/

// Used from http://stackoverflow.com/questions/216823/whats-the-best-way-to-trim-stdstring
// trim from start
std::string &ltrim(std::string &s) {
    s.erase(s.begin(), 
	    std::find_if(s.begin(), 
			 s.end(), 
			 std::not1(std::ptr_fun<int, int>(std::isspace))));
    return s;
}

// trim from end
std::string &rtrim(std::string &s) {
    s.erase(
	    std::find_if(s.rbegin(), 
			 s.rend(), 
			 std::not1(std::ptr_fun<int, int>(std::isspace))).base(), 
	    s.end());
    return s;
}

// trim from both ends
std::string &trim(std::string &s) {
    return ltrim(rtrim(s));
}
