#include <sstream>
#include <iomanip>
#include "book.h"
#include "util.h"

using namespace std;

std::set<std::string> Book::keywords() const{
  std::set<std::string> result = parseStringToWords(name_);
  std::set<std::string> authors = parseStringToWords(author_);
  result.insert(authors.begin(),authors.end());
  result.insert(isbn_);
  return result;
}

std::string Book::displayString() const{
  std::string output = name_ +"\nAuthor: " + author_+
                       " ISBN: " +isbn_ +"\n"+
                       std::to_string(price_)+" "+ 
                       std::to_string(qty_) + " left.";
  return output;
}

void Book::dump(std::ostream& os) const
{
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
