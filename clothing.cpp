#include <sstream>
#include <iomanip>
#include "clothing.h"
#include "util.h"

using namespace std;
// parse the name to create key words and insert them into results set
std::set<std::string> Clothing::keywords() const{
  std::set<std::string> result = parseStringToWords(name_);
  std::set<std::string> brands = parseStringToWords(brand_); // do the same for band name because the band can be multiple words
  result.insert(brands.begin(),brands.end()); // insert overload that takes a start and end iterator and adds all the elements inbetween
  return result;
}

std::string Clothing::displayString() const{ // Build string based on criteria
  std::string output = name_ +"\nSize: " + size_+
                       " Brand: " +brand_ +"\n"+
                       std::to_string(price_)+" "+ 
                       std::to_string(qty_) + " left.";
  return output;
}

void Clothing::dump(std::ostream& os) const
{ // pass in object specific information into what ever os stream objected i passed in
    os << category_ << "\n" << name_ << "\n" << price_ << "\n" << qty_ << "\n" << size_<< "\n"<< brand_<<endl;
}

std::string Clothing::getSize() const
{
    return size_;
}

std::string Clothing::getBrand() const
{
    return brand_;
}

bool Clothing::isMatch(std::vector<std::string>& searchTerms) const{
  return false;
}