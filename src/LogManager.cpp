#include "LogManager.hpp"
#include "Exception.hpp"
#include <iomanip>

void LogManager::addTransaction(Transaction& transaction) {
    int existing_transaction_cnt = finance_file_.size();
    if (existing_transaction_cnt == 0) {
        transaction.expenseSum = 0;
        transaction.incomeSum = 0;
    } else {
        Transaction last_transaction =
            finance_file_.read(existing_transaction_cnt - 1);
        transaction.expenseSum = last_transaction.expenseSum;
        transaction.incomeSum = last_transaction.incomeSum;
    }
    if (transaction.type == CommandType::BOOK_BUY) {
        transaction.incomeSum += transaction.totalCost;
    } else if (transaction.type == CommandType::BOOK_IMPORT) {
        transaction.expenseSum += transaction.totalCost;
    }
    finance_file_.append(std::move(transaction));
}

void LogManager::addOperation(Operation& operation) {
    operation_file_.append(operation);
}

int LogManager::nextOperationNo() { return operation_file_.size(); }

void LogManager::showFinance(std::optional<size_t> count) {
    int existing_transaction_cnt = finance_file_.size();
    Transaction last_transaction;
    size_t total_income = 0;
    size_t total_expense = 0;
    if (count == std::nullopt) {
        if (existing_transaction_cnt == 0) {
            std::cout << "+ 0.00 - 0.00\n";
        } else {
            last_transaction = finance_file_.read(existing_transaction_cnt - 1);
            total_income = last_transaction.incomeSum;
            total_expense = last_transaction.expenseSum;
            std::cout << "+ " << std::fixed << std::setprecision(2)
                      << (double)total_income / 100 << " - "
                      << (double)total_expense / 100 << "\n";
        }
    } else {
        if (count < 0 || count > existing_transaction_cnt) {
            throw Error("Invalid");
        }
        if (count == 0) {
            std::cout << '\n';
            return;
        } else if (count == existing_transaction_cnt) {
            last_transaction = finance_file_.read(existing_transaction_cnt - 1);
            total_income = last_transaction.incomeSum;
            total_expense = last_transaction.expenseSum;
            std::cout << "+ " << std::fixed << std::setprecision(2)
                      << (double)total_income / 100 << " - "
                      << (double)total_expense / 100 << "\n";
        } else {
            last_transaction = finance_file_.read(existing_transaction_cnt - 1);
            Transaction old_transaction = finance_file_.read(
                existing_transaction_cnt - 1 - count.value());
            total_income =
                last_transaction.incomeSum - old_transaction.incomeSum;
            total_expense =
                last_transaction.expenseSum - old_transaction.expenseSum;
            std::cout << "+ " << std::fixed << std::setprecision(2)
                      << (double)total_income / 100 << " - "
                      << (double)total_expense / 100 << "\n";
        }
    }
}
void LogManager::reportFinance() {
    // TODO
}