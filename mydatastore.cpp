#include "mydatastore.h"
#include <iostream>
#include <sstream>


using namespace std;

MyDataStore::MyDataStore(){};
MyDataStore::~MyDataStore(){ // deallocate dynamically allocated 
  // iterate the product vector with an iterator to deallocate each product pointer
  for(std::vector<Product*>::iterator it = products_.begin(); it!=products_.end();it++){
    delete *it;
  } // iterate the user map with an iterator to deallocate each user pointer
  for(std::map<std::string, User*>::iterator it = users_.begin();it!=users_.end();it++){
    delete it->second;
  }
};

/**
  * Adds a product to the data store
  */
void MyDataStore::addProduct(Product* p){
  products_.push_back(p); // add this product to the products list
  // Pull keywords associated with with this product then for each key add the product ot its index
  std::set<std::string> keys = p->keywords();
  for( std::string key:keys){
    std::string lowKey = convToLower(key);
    indexMap_[lowKey].insert(p);
  }
}

/**
  * Adds a user to the data store
  */
void MyDataStore::addUser(User* u){
  users_[convToLower(u->getName())] = u; // pull the name from the user object then use that name as the key for the user object in the user index
}

/**
  * Performs a search of products whose keywords match the given "terms"
  *  type 0 = AND search (intersection of results for each term) while
  *  type 1 = OR search (union of results for each term)
  */
std::vector<Product*> MyDataStore::search(std::vector<std::string>& terms, int type){
  std::set<Product*> result;

  if(terms.empty()){return{};} // return nothing if nothing is searched
  if (type==0){
    std::string first = convToLower(terms[0]);
    result = indexMap_[first]; // add the first terms hits 
    for(size_t i=0;i<terms.size();i++){ // intersect the first terms hits with all other key hit sets
      std::string term = convToLower(terms[i]);
      result = setIntersection(result,indexMap_[term]);
    }
  }else{
    for(size_t i=0;i<terms.size();i++){ // for all the terms add their associated hits
      std::string term = convToLower(terms[i]);
      result = setUnion(result,indexMap_[term]);
    }
  }
  return std::vector<Product*>(result.begin(),result.end()); // convert the set into a vector and return it
}


/**
  * Reproduce the database file from the current Products and User values
  */
void MyDataStore::dump(std::ostream& ofile){
  ofile<<"<products>"<<endl;
  for(Product* p:products_){ // for each product dump it to ofile
    p->dump(ofile);
  }
  ofile<<"</products>"<<endl;
  ofile<<"<users>"<< endl;
  for(std::map<std::string, User*>::iterator it = users_.begin();it !=users_.end(); it++){
    it->second->dump(ofile); // for each user in the user map dump to ofile
  }
  ofile<<"</users>"<<endl;
}

void MyDataStore::addCart(const std::string& username, Product* p){
  std::string name = convToLower(username);

  if(users_.find(name)==users_.end()){ // check if user is in the users map
    cout<< "Invalid request"<<endl;
    return;
  }
  carts_[name].push_back(p); // pull the cart vector associated with the username and add the product
}

void MyDataStore::viewCart(const std::string& username)const{
  std::string name = convToLower(username);
  // find the cart associated with the user
  std::map<std::string, std::vector<Product*>>::const_iterator it = carts_.find(name);
  if(users_.find(name)==users_.end()){ // check if the user is in the users map
    cout<< "Invalid username"<<endl;
    return;
  }
  if(it == carts_.end()||it->second.empty()){ // if no cart exists for this user or its empty then return nothing
    return;
  }

  // print each item in the user's cart with an index
  int index = 1;
  for(std::vector<Product*>::const_iterator pit = it->second.begin();pit != it->second.end(); ++pit){
    cout<<"Item "<<index<< endl;
    cout<<(*pit)->displayString()<<endl; // display product info using virtual displaystring method
    index++;
  }
}

void MyDataStore::buyCart(const std::string& username){
  std::string name = convToLower(username);

  // check if users is in the users map
  if(users_.find(name)==users_.end()){
    cout<< "Invalid username"<<endl;
    return;
  }
  User* user = users_[name]; // pull the user object given their username
  std::vector<Product*>& cart = carts_[name]; // pull their cart vector of products
  std::vector<Product*> remaining; // create a vector for products that arent bought

  for(size_t i = 0; i<cart.size();i++){ // iterate the cart vector 
    Product* p = cart[i]; 
    if(p->getQty()>0&&user->getBalance()>=p->getPrice()){ // if they can afford the next product then deduct the price and decrement the product's stock
      user->deductAmount(p->getPrice());
      p->subtractQty(1);
    }else{
      remaining.push_back(p); // if it wasn't bought then add it to the lsit of product that will remain on their cart
    }
  }
  cart = remaining; // assign the cart to list of remaining products
}

