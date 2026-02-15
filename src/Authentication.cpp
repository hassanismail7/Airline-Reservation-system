#include"../inc/Authentication.h"

Authentication::Authentication(UserStorage& us):userstorage(us){

}

User* Authentication::login(const std::string& username, const std::string& password){
    for(const auto& u : userstorage.getusers()){
        if(username == u->getusername() && password == u->getPassword() ) {
            return u.get();
        }
    }
    return nullptr;
}
