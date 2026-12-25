#pragma once
#include "Type.hpp"
#include "FileManager.hpp"
#include "BlockList.hpp"

class LogManager {
   private:
    FileManager<Transaction> finance_file_;
    FileManager<Operation> operation_file_;

   public:
    LogManager()
        : finance_file_("data/transations.dat"),
          operation_file_("data/operations.dat") {}
    void addTransaction(Transaction& transaction);
    void addOperation(Operation& operation);
    int nextOperationNo();
    void showFinance(std::optional<size_t> count);
    void reportFinance();
};