#ifndef BOOK_H
#define BOOK_H
#include "product.h"

class Book: public Product{
public:
    // Book constructor initializes the base-class product and then sets the derived specific members 
    Book(const std::string name, double price, int qty, const std::string isbn, const std::string author):Product("book",name,price,qty), isbn_(isbn),author_(author){}

    /**
     * Returns the appropriate keywords that this product should be associated with
     */
    std::set<std::string> keywords() const override;

    /**
     * Allows for a more detailed search beyond simple keywords
     */
    bool isMatch(std::vector<std::string>& searchTerms) const override;

    /**
     * Returns a string to display the product info for hits of the search
     */
    std::string displayString() const override;

    /**
     * Outputs the product info in the database format
     */
    void dump(std::ostream& os) const override;

    /**
     * Accessors and mutators
     */
    std::string getAuthor() const;
    std::string getISBN() const;

protected:

    // private members for book specific products
    std::string isbn_, author_;

};
#endif
