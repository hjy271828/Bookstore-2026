#pragma once
#include "../server.hpp"

class Command {
   private:
   public:
    virtual int requirePrivilege();
    virtual void execute(Server& server);
};