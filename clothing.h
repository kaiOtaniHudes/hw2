#ifndef CLOTHING_H
#define CLOTHING_H
#include "product.h"

class Clothing: public Product{
public:
    // clothing constructor initializes the base-class product and then sets the derived specific members 
    Clothing(const std::string name, double price, int qty, const std::string size, const std::string brand):Product("clothing",name,price,qty), size_(size),brand_(brand){}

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
    std::string getSize() const;
    std::string getBrand() const;

protected:
    // private members for clothing specific products
    std::string size_, brand_;

};
#endif
