#include <sstream>
#include <iomanip>
#include "movie.h"
#include "util.h"

using namespace std;

// parse the name to create key words and insert them into results set
std::set<std::string> Movie::keywords() const{
  std::set<std::string> result = parseStringToWords(name_);
  result.insert(convToLower(genre_)); // insert movie specific key
  return result;
}

std::string Movie::displayString() const{  // Build string based on criteria
  std::string output = name_ +"\nGenre: " + genre_+
                       " Rating: " +rating_ +"\n"+
                       std::to_string(price_)+" "+ 
                       std::to_string(qty_) + " left.";
  return output;
}

void Movie::dump(std::ostream& os) const
{ // pass in object specific information into what ever os stream objected i passed in
    os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << "\n" << genre_<< "\n"<< rating_<<endl;
}

std::string Movie::getGenre() const
{
    return genre_;
}

std::string Movie::getRating() const
{
    return rating_;
}

bool Movie::isMatch(std::vector<std::string>& searchTerms) const{
  return false;
}