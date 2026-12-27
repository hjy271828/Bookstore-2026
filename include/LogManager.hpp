#pragma once
#include "Type.hpp"
#include "FileManager.hpp"
#include "BlockList.hpp"

class LogManager {
   private:
    FileManager<Transaction> finance_file_;
    FileManager<Operation> operation_file_;
    struct EmployeeStats {
        int total_cnt = 0;
        int success_cnt = 0;
        int failed_cnt = 0;
        int buy_cnt = 0;
        int import_cnt = 0;
        int modify_cnt = 0;
        std::vector<int> operation_positions;
    };

   public:
    LogManager()
        : finance_file_("data/transactions.dat"),
          operation_file_("data/operations.dat") {}
    void addTransaction(Transaction& transaction);
    void addOperation(Operation& operation);
    int nextOperationNo();
    void showFinance(std::optional<size_t> count);
    void reportFinance();
    void reportEmployee();
    void showLog();
};