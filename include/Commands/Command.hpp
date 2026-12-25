#pragma once
#include "Server.hpp"
class Command {
   public:
    virtual int requiredPrivilege() const = 0;
    virtual void execute(Server& server) = 0;
    virtual ~Command() = default;
    virtual void fillOperation(Operation& op, Server& server) const = 0;
};