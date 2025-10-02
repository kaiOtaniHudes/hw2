#include "mydatastore.h"
#include <iostream>
#include <sstream>


using namespace std;

MyDataStore::MyDataStore(){};
MyDataStore::~MyDataStore(){
  for(std::vector<Product*>::iterator it = products_.begin(); it!=products_.end();it++){
    delete *it;
  }
  for(std::map<std::string, User*>::iterator it = users_.begin();it!=users_.end();it++){
    delete it->second;
  }
};

/**
  * Adds a product to the data store
  */
void MyDataStore::addProduct(Product* p){
  products_.push_back(p);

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
  users_[convToLower(u->getName())] = u;
}

/**
  * Performs a search of products whose keywords match the given "terms"
  *  type 0 = AND search (intersection of results for each term) while
  *  type 1 = OR search (union of results for each term)
  */
std::vector<Product*> MyDataStore::search(std::vector<std::string>& terms, int type){
  
  
  std::set<Product*> result;

  if(terms.empty()){return{};}
  if (type==0){
    std::string first = convToLower(terms[0]);
    result = indexMap_[first];
    for(size_t i=0;i<terms.size();i++){
      std::string term = convToLower(terms[i]);
      result = setIntersection(result,indexMap_[term]);
    }
  }else{
    for(size_t i=0;i<terms.size();i++){
      std::string term = convToLower(terms[i]);
      result = setUnion(result,indexMap_[term]);
    }
  }
  return std::vector<Product*>(result.begin(),result.end());
}


/**
  * Reproduce the database file from the current Products and User values
  */
void MyDataStore::dump(std::ostream& ofile){
  ofile<<"<products>"<<endl;
  for(Product* p:products_){
    p->dump(ofile);
  }
  ofile<<"</products>"<<endl;
  ofile<<"<users>"<< endl;
  for(std::map<std::string, User*>::iterator it = users_.begin();it !=users_.end(); it++){
    it->second->dump(ofile);
  }
  ofile<<"</users>"<<endl;
}

void MyDataStore::addCart(const std::string& username, Product* p){
  std::string name = convToLower(username);

  if(users_.find(name)==users_.end()){
    cout<< "Invalid request"<<endl;
    return;
  }
  carts_[name].push_back(p);
}

void MyDataStore::viewCart(const std::string& username)const{
  std::string name = convToLower(username);
  std::map<std::string, std::vector<Product*>>::const_iterator it = carts_.find(name);
  
  if(users_.find(name)==users_.end()){
    cout<< "Invalid username"<<endl;
    return;
  }
  if(it == carts_.end()||it->second.empty()){
    return;
  }
  int index = 1;
  for(std::vector<Product*>::const_iterator pit = it->second.begin();pit != it->second.end(); ++pit){
    cout<<"Item "<<index<< endl;
    cout<<(*pit)->displayString()<<endl;
    index++;
  }
}

void MyDataStore::buyCart(const std::string& username){
  std::string name = convToLower(username);
  if(users_.find(name)==users_.end()){
    cout<< "Invalid username"<<endl;
    return;
  }
  User* user = users_[name];
  std::vector<Product*>& cart = carts_[name];
  std::vector<Product*> remaining;

  for(size_t i = 0; i<cart.size();i++){
    Product* p = cart[i];
    if(p->getQty()>0&&user->getBalance()>=p->getPrice()){
      user->deductAmount(p->getPrice());
      p->subtractQty(1);
    }else{
      remaining.push_back(p);
    }
  }
  cart = remaining;
}


// private:
// std::vector<product*> products_;
// std::map<std::string, User*> users_;
// std::map<std::string, std::vector<Product*>> carts_;
// std::map<std::string, std::set<Product*>> indexMap_;
