#include "LogManager.hpp"
#include "Exception.hpp"
#include "Utils.hpp"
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
    int finance_cnt = finance_file_.size();
    size_t total_income = 0;
    size_t total_expense = 0;
    int buy_cnt = 0;
    int import_cnt = 0;
    const int DIVIDE_WIDTH = 2;
    const int ID_WIDTH = 6;
    const int OPERATOR_WIDTH = 30;
    const int TYPE_WIDTH = 6;
    const int ISBN_WIDTH = 20;
    const int QUANTITY_WIDTH = 10;
    const int INCOME_WIDTH = 13;
    const int EXPENSE_WIDTH = 13;
    const int TABLE_WIDTH = ID_WIDTH + OPERATOR_WIDTH + TYPE_WIDTH +
                            ISBN_WIDTH + QUANTITY_WIDTH + INCOME_WIDTH +
                            EXPENSE_WIDTH + 8 * DIVIDE_WIDTH;

    std::cout << std::string(TABLE_WIDTH, '=') << '\n';
    std::cout << std::string((TABLE_WIDTH - 16) / 2, ' ') << "FINANCIAL REPORT"
              << '\n';
    std::cout << std::string(TABLE_WIDTH, '=') << '\n';

    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(ID_WIDTH) << "ID";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
              << std::setw(OPERATOR_WIDTH) << "Operator";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
              << std::setw(TYPE_WIDTH) << "Type";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
              << std::setw(ISBN_WIDTH) << "ISBN";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(QUANTITY_WIDTH) << "Quantity";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(INCOME_WIDTH) << "Income";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(EXPENSE_WIDTH) << "Expense"
              << "\n";

    std::cout << std::string(TABLE_WIDTH, '-') << '\n';

    for (int i = 0; i < finance_cnt; ++i) {
        Transaction cur_transaction = finance_file_.read(i);
        int ID = i + 1;
        FixedString<30> Operator = cur_transaction.userID;
        std::string Type =
            (cur_transaction.type == CommandType::BOOK_BUY) ? "BUY" : "IMPORT";
        FixedString<20> ISBN = cur_transaction.isbn;
        size_t Quantity = cur_transaction.quantity;
        size_t Income = (cur_transaction.type == CommandType::BOOK_BUY)
                            ? cur_transaction.totalCost
                            : 0;
        size_t Expense = (cur_transaction.type == CommandType::BOOK_IMPORT)
                             ? cur_transaction.totalCost
                             : 0;
        total_expense = cur_transaction.expenseSum;
        total_income = cur_transaction.incomeSum;
        if (cur_transaction.type == CommandType::BOOK_IMPORT) {
            import_cnt++;
        } else {
            buy_cnt++;
        }

        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
                  << std::setw(ID_WIDTH) << ID;
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(OPERATOR_WIDTH) << Operator;
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(TYPE_WIDTH) << Type;
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(ISBN_WIDTH) << ISBN;
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
                  << std::setw(QUANTITY_WIDTH) << Quantity;
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
                  << std::setw(INCOME_WIDTH) << formatMoney(Income);
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
                  << std::setw(EXPENSE_WIDTH) << formatMoney(Expense) << "\n";
    }

    std::cout << std::string(TABLE_WIDTH, '-') << '\n';

    std::cout << std::string(DIVIDE_WIDTH, ' ') << "TOTAL"
              << std::string(ID_WIDTH + OPERATOR_WIDTH + TYPE_WIDTH +
                                 ISBN_WIDTH + QUANTITY_WIDTH +
                                 6 * DIVIDE_WIDTH - DIVIDE_WIDTH - 5,
                             ' ');
    std::cout << std::right << std::setw(INCOME_WIDTH)
              << formatMoney(total_income);
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(EXPENSE_WIDTH) << formatMoney(total_expense)
              << "\n\n";

    std::cout << std::string(DIVIDE_WIDTH, ' ') << "Financial Summary" << '\n';
    std::cout << std::string(TABLE_WIDTH, '-') << '\n';

    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left << std::setw(21)
              << "Total Transactions" << std::right << std::setw(ID_WIDTH)
              << import_cnt + buy_cnt << '\n';
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left << std::setw(21)
              << "Buy Transactions" << std::right << std::setw(ID_WIDTH)
              << buy_cnt << '\n';
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left << std::setw(21)
              << "Import Transactions" << std::right << std::setw(ID_WIDTH)
              << import_cnt << '\n';

    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left << std::setw(21)
              << "Total Income" << std::right << std::setw(20)
              << formatMoney(total_income) << "\n";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left << std::setw(21)
              << "Total Expense" << std::right << std::setw(20)
              << formatMoney(total_expense) << "\n";

    if (total_income >= total_expense) {
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(21) << "Net Cash Flow" << std::right
                  << std::setw(20) << formatMoney(total_income - total_expense)
                  << "\n";
    } else {
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(21) << "Net Cash Flow" << std::right
                  << std::setw(20)
                  << ("-" + formatMoney(total_expense - total_income)) << "\n";
    }
    std::cout << std::string(TABLE_WIDTH, '=') << '\n';
}