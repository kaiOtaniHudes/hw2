#ifndef MOVIE_H
#define MOVIE_H
#include "product.h"

class Movie: public Product{
public:
    // Movie constructor initializes the base-class product and then sets the derived specific members 
    Movie(const std::string name, double price, int qty, const std::string genre, const std::string rating):Product("movie",name,price,qty), genre_(genre),rating_(rating){}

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
    std::string getGenre() const;
    std::string getRating() const;

protected:
// private members for movie specific products
    std::string genre_, rating_;

};
#endif
