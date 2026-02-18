#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <sstream>
#include <algorithm>

int main(){
    std::ifstream file("test.txt");
    std::map<std::string, int> endp;
    std::map<std::string, int> error;
    std::string line;
    int linecount=0;

    while (std::getline(file,line)){
        linecount++;

        std::stringstream ss(line);
        std::string ip_address, time_stamp, http_method, endpoint, statuscode;
        ss >> ip_address >> time_stamp >> http_method >> endpoint >> statuscode;
        endp[endpoint]++;

        if (std::stoi(statuscode)>=500){
            error["server"]++; }
        else if (std::stoi(statuscode)>=400){
            error["client"]++; }
        else if (std::stoi(statuscode)>=200){
            error["success"]++; }
    }

    file.close();

    std::vector<std::pair<std::string, int>> placeholder(endp.begin(), endp.end());
    std::sort(placeholder.begin(),placeholder.end(),[](const auto& a, const auto& b) {return a.second > b.second;});
    
    
    std::cout << "Total requests: " << linecount << std::endl;
    std::cout << "Successful requests: " << error["success"] << std::endl;
    std::cout << "Client errors: " << error["client"] << std::endl;
    std::cout << "Server errors: " << error["server"] << std::endl;
    std::cout << "Top 3 endpoints:" << std::endl;
    
    int count =0;
    for (size_t i=0 ; i<3 ; i++){
        std::cout << placeholder[i].first << " " << placeholder[i].second << std::endl;
    }
    
}