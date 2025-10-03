#include <sstream>
#include <iomanip>
#include "book.h"
#include "util.h"

using namespace std;

// parse the name to create key words and insert them into results set
std::set<std::string> Book::keywords() const{
  std::set<std::string> result = parseStringToWords(name_);
  std::set<std::string> authors = parseStringToWords(author_); // parse the author string for multiple authors and first/last
  result.insert(authors.begin(),authors.end());  // insert overload that takes a start and end iterator and adds all the elements inbetween
  result.insert(isbn_); // book specific key
  return result;
}

std::string Book::displayString() const{  // Build string based on criteria
  std::string output = name_ +"\nAuthor: " + author_+
                       " ISBN: " +isbn_ +"\n"+
                       std::to_string(price_)+" "+ 
                       std::to_string(qty_) + " left.";
  return output;
}

void Book::dump(std::ostream& os) const
{ // pass in object specific information into what ever os stream objected i passed in
    os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << "\n" << isbn_<< "\n"<< author_<<endl;
}

std::string Book::getAuthor() const
{
    return author_;
}

std::string Book::getISBN() const
{
    return isbn_;
}

bool Book::isMatch(std::vector<std::string>& searchTerms) const{
  return false;
}
