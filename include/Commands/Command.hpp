#pragma once
#include "../Server.hpp"
class Command {
   public:
    virtual int requiredPrivilege() const;
    virtual void execute(Server& server);
    virtual ~Command();
};