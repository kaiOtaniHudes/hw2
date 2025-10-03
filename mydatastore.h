#ifndef MYDATASTORE_H
#define MYDATASTORE_H
#include <string>
#include <set>
#include <vector>
#include <map>
#include "datastore.h"
#include "util.h"
#include "product.h"
#include "user.h"

class MyDataStore: public DataStore{
public:
    //~DataStore() { }
    MyDataStore();
    ~MyDataStore();
    /**
     * Adds a product to the data store
     */
    void addProduct(Product* p) override;

    /**
     * Adds a user to the data store
     */
    void addUser(User* u) override;

    /**
     * Performs a search of products whose keywords match the given "terms"
     *  type 0 = AND search (intersection of results for each term) while
     *  type 1 = OR search (union of results for each term)
     */
    std::vector<Product*> search(std::vector<std::string>& terms, int type) override;

    /**
     * Reproduce the database file from the current Products and User values
     */
    void dump(std::ostream& ofile) override;

    void addCart(const std::string& username, Product* p);
    void viewCart(const std::string& username)const;
    void buyCart(const std::string& username);

private:
  std::vector<Product*> products_; // vector for the list of derived products
  std::map<std::string, User*> users_; // map for usernames to theier user objets
  std::map<std::string, std::vector<Product*>> carts_; // map for username to their vector list of products
  std::map<std::string, std::set<Product*>> indexMap_; // map for keywords to the products associated with a given keyword

};

#endif
