#pragma once
#include "Type.hpp"
#include "FileManager.hpp"
#include "BlockList.hpp"

class LogManager {
   private:
    FileManager<Transaction> finance_file_;

   public:
    LogManager() : finance_file_("data/transations.dat") {}
    void addTransaction(Transaction& transaction);
    void showFinance(std::optional<size_t> count);
    void reportFinance();
};