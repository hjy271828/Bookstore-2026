#pragma once

#include <iostream>
#include <vector>
class Server {
   public:
    void run();
    void dispatch(std::vector<std::string> tokens);
};