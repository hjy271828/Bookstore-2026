#include "LogManager.hpp"
#include "Exception.hpp"
#include "Utils.hpp"
#include <iomanip>
#include <map>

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

void LogManager::reportEmployee() {
    const int DIVIDE_WIDTH = 2;
    const int EMPLOYEE_WIDTH = 30;
    const int TOTAL_WIDTH = 10;
    const int SUCCESS_WIDTH = 10;
    const int FAILED_WIDTH = 10;
    const int BUY_WIDTH = 8;
    const int IMPORT_WIDTH = 8;
    const int MODIFY_WIDTH = 8;
    const int OP_NO_WIDTH = 6;
    const int COMMAND_WIDTH = 8;
    const int TARGET_WIDTH = 60;
    const int STATUS_WIDTH = 8;
    const int DETAILS_WIDTH = 60;
    const int TABLE_WIDTH =
        std::max(EMPLOYEE_WIDTH + TOTAL_WIDTH + SUCCESS_WIDTH + FAILED_WIDTH +
                     BUY_WIDTH + IMPORT_WIDTH + MODIFY_WIDTH + 8 * DIVIDE_WIDTH,
                 OP_NO_WIDTH + COMMAND_WIDTH + TARGET_WIDTH + STATUS_WIDTH +
                     DETAILS_WIDTH + 6 * DIVIDE_WIDTH);

    std::map<FixedString<30>, EmployeeStats> employee_map;
    int total_employee_op_cnt = 0;
    int total_success_cnt = 0;
    int total_failed_cnt = 0;
    int total_buy_cnt = 0;
    int total_import_cnt = 0;
    int total_modify_cnt = 0;
    int total_op_cnt = operation_file_.size();
    for (int i = 0; i < total_op_cnt; ++i) {
        Operation cur_operation = operation_file_.read(i);
        if (cur_operation.privilege != 3) {
            continue;
        }
        EmployeeStats& cur_employee_stats = employee_map[cur_operation.userID];
        total_employee_op_cnt++;
        cur_employee_stats.total_cnt++;
        if (cur_operation.success) {
            total_success_cnt++;
            cur_employee_stats.success_cnt++;
            switch (cur_operation.type) {
                case CommandType::BOOK_BUY:
                    total_buy_cnt++;
                    cur_employee_stats.buy_cnt++;
                    break;
                case CommandType::BOOK_IMPORT:
                    total_import_cnt++;
                    cur_employee_stats.import_cnt++;
                    break;
                case CommandType::BOOK_MODIFY:
                    total_modify_cnt++;
                    cur_employee_stats.modify_cnt++;
                    break;
            }
        } else {
            total_failed_cnt++;
            cur_employee_stats.failed_cnt++;
        }
        cur_employee_stats.operation_positions.push_back(i);
    }

    std::cout << std::string(TABLE_WIDTH, '=') << '\n';
    std::cout << std::string((TABLE_WIDTH - 21) / 2, ' ')
              << "EMPLOYEE WORK REPORT" << '\n';
    std::cout << std::string(TABLE_WIDTH, '=') << '\n';

    std::cout << std::string(DIVIDE_WIDTH, ' ') << "Employee Summary" << '\n';
    std::cout << std::string(TABLE_WIDTH, '-') << '\n';
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
              << std::setw(EMPLOYEE_WIDTH) << "Employee";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(TOTAL_WIDTH) << "Total";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(SUCCESS_WIDTH) << "Success";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(FAILED_WIDTH) << "Failed";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(BUY_WIDTH) << "Buy";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(IMPORT_WIDTH) << "Import";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(MODIFY_WIDTH) << "Modify" << '\n';
    std::cout << std::string(TABLE_WIDTH, '-') << '\n';

    for (const auto& cur_employee : employee_map) {
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(EMPLOYEE_WIDTH) << cur_employee.first;
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
                  << std::setw(TOTAL_WIDTH) << cur_employee.second.total_cnt;
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
                  << std::setw(SUCCESS_WIDTH)
                  << cur_employee.second.success_cnt;
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
                  << std::setw(FAILED_WIDTH) << cur_employee.second.failed_cnt;
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
                  << std::setw(BUY_WIDTH) << cur_employee.second.buy_cnt;
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
                  << std::setw(IMPORT_WIDTH) << cur_employee.second.import_cnt;
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
                  << std::setw(MODIFY_WIDTH) << cur_employee.second.modify_cnt
                  << '\n';
    }
    std::cout << std::string(TABLE_WIDTH, '-') << '\n';

    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
              << std::setw(EMPLOYEE_WIDTH) << "TOTAL";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(TOTAL_WIDTH) << total_employee_op_cnt;
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(SUCCESS_WIDTH) << total_success_cnt;
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(FAILED_WIDTH) << total_failed_cnt;
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(BUY_WIDTH) << total_buy_cnt;
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(IMPORT_WIDTH) << total_import_cnt;
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(MODIFY_WIDTH) << total_modify_cnt << '\n';

    std::cout << std::string(TABLE_WIDTH, '=') << '\n';
    std::cout << std::string((TABLE_WIDTH - 17) / 2, ' ') << "OPERATION DETAILS"
              << '\n';
    std::cout << std::string(TABLE_WIDTH, '=') << '\n';

    for (const auto& cur_employee : employee_map) {
        std::cout << "\n"
                  << std::string(DIVIDE_WIDTH, ' ')
                  << "Employee: " << cur_employee.first << '\n';
        std::cout << std::string(TABLE_WIDTH, '-') << '\n';

        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
                  << std::setw(OP_NO_WIDTH) << "OP No.";
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(COMMAND_WIDTH) << "Command";
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(TARGET_WIDTH) << "Target";
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(STATUS_WIDTH) << "Status";
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(DETAILS_WIDTH) << "Details" << '\n';

        std::cout << std::string(TABLE_WIDTH, '-') << '\n';
        int cur_employee_op_cnt =
            cur_employee.second.operation_positions.size();
        for (int i = 0; i < cur_employee_op_cnt; ++i) {
            Operation cur_operation = operation_file_.read(
                cur_employee.second.operation_positions[i]);
            std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
                      << std::setw(OP_NO_WIDTH) << cur_operation.opNo;
            std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                      << std::setw(COMMAND_WIDTH)
                      << commandTypeToString(cur_operation.type);
            std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                      << std::setw(TARGET_WIDTH) << cur_operation.target;
            std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                      << std::setw(STATUS_WIDTH)
                      << (cur_operation.success ? "SUCCESS" : "FAILED");
            std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                      << std::setw(DETAILS_WIDTH) << cur_operation.args << '\n';
        }
        std::cout << std::string(TABLE_WIDTH, '-') << '\n';
    }
    std::cout << std::string(TABLE_WIDTH, '=') << '\n';
}

void LogManager::showLog() {
    const int DIVIDE_WIDTH = 2;
    const int OP_NO_WIDTH = 6 + 2;
    const int OPERATOR_WIDTH = 30;
    const int COMMAND_WIDTH = 8;
    const int TARGET_WIDTH = 60;
    const int DETAILS_WIDTH = 80;
    const int SUCCESS_WIDTH = 10;
    const int TABLE_WIDTH = 144;
    const int INFORMATION_WIDTH = 12;
    const int INCOME_WIDTH = 13;
    const int SUMMARY_WIDTH = 34 - 13;

    std::cout << std::string(TABLE_WIDTH, '=') << '\n';
    std::cout << std::string((TABLE_WIDTH - 10) / 2, ' ') << "SYSTEM LOG"
              << '\n';
    std::cout << std::string(TABLE_WIDTH, '=') << '\n';

    int cur_operation_pos = 0;
    int cur_transaction_pos = 0;
    int success_cnt = 0;
    int failed_cnt = 0;
    size_t total_income = 0;
    size_t total_expense = 0;
    int total_operation_cnt = operation_file_.size();
    int total_transaction_cnt = finance_file_.size();
    if (total_transaction_cnt > 0) {
        Transaction last_transaction =
            finance_file_.read(total_transaction_cnt - 1);
        total_income = last_transaction.incomeSum;
        total_expense = last_transaction.expenseSum;
    }
    while (cur_transaction_pos < total_transaction_cnt) {
        Operation cur_operation = operation_file_.read(cur_operation_pos);
        Transaction cur_transaction = finance_file_.read(cur_transaction_pos);

        std::cout << std::string(DIVIDE_WIDTH, ' ') << "["
                  << addZeroToNumber(cur_operation.opNo, OP_NO_WIDTH - 2)
                  << ']';
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(OPERATOR_WIDTH) << cur_operation.userID;
        std::cout << std::string(DIVIDE_WIDTH, ' ') << "("
                  << cur_operation.privilege << ")";
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(COMMAND_WIDTH)
                  << commandTypeToString(cur_operation.type);
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(SUCCESS_WIDTH)
                  << (cur_operation.success ? "SUCCESS" : "FAILED") << '\n';
        std::cout << std::string(DIVIDE_WIDTH * 2 + OP_NO_WIDTH, ' ')
                  << std::left << std::setw(INFORMATION_WIDTH) << "Target";
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(TARGET_WIDTH) << cur_operation.target << '\n';
        std::cout << std::string(DIVIDE_WIDTH * 2 + OP_NO_WIDTH, ' ')
                  << std::left << std::setw(INFORMATION_WIDTH) << "Details";
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(DETAILS_WIDTH) << cur_operation.args << '\n';

        if (cur_operation.opNo == cur_transaction.opNo) {
            std::cout << std::string(DIVIDE_WIDTH * 2 + OP_NO_WIDTH, ' ')
                      << std::left << std::setw(INFORMATION_WIDTH)
                      << "Transaction";
            std::cout << std::string(DIVIDE_WIDTH, ' ')
                      << (cur_transaction.type == CommandType::BOOK_BUY
                              ? "INCOME"
                              : "EXPENSE")
                      << std::string(DIVIDE_WIDTH, ' ')
                      << formatMoney(cur_transaction.totalCost) << '\n';
            std::cout << std::string(DIVIDE_WIDTH * 2 + OP_NO_WIDTH, ' ')
                      << std::left << std::setw(INFORMATION_WIDTH)
                      << "Cumulative";
            std::cout << std::string(DIVIDE_WIDTH, ' ') << "+ "
                      << formatMoney(cur_transaction.incomeSum) << " - "
                      << formatMoney(cur_transaction.expenseSum) << '\n';

            cur_operation_pos++;
            cur_transaction_pos++;
        } else {
            cur_operation_pos++;
        }

        if (cur_operation.success) {
            success_cnt++;
        } else {
            failed_cnt++;
        }
    }

    while (cur_operation_pos < total_operation_cnt) {
        Operation cur_operation = operation_file_.read(cur_operation_pos);

        std::cout << std::string(DIVIDE_WIDTH, ' ') << "["
                  << addZeroToNumber(cur_operation.opNo, OP_NO_WIDTH - 2)
                  << ']';
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(OPERATOR_WIDTH) << cur_operation.userID;
        std::cout << std::string(DIVIDE_WIDTH, ' ') << "("
                  << cur_operation.privilege << ")";
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(COMMAND_WIDTH)
                  << commandTypeToString(cur_operation.type);
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(SUCCESS_WIDTH)
                  << (cur_operation.success ? "SUCCESS" : "FAILED") << '\n';
        std::cout << std::string(DIVIDE_WIDTH * 2 + OP_NO_WIDTH, ' ')
                  << std::left << std::setw(INFORMATION_WIDTH) << "Target";
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(TARGET_WIDTH) << cur_operation.target << '\n';
        std::cout << std::string(DIVIDE_WIDTH * 2 + OP_NO_WIDTH, ' ')
                  << std::left << std::setw(INFORMATION_WIDTH) << "Details";
        std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
                  << std::setw(DETAILS_WIDTH) << cur_operation.args << '\n';

        cur_operation_pos++;

        if (cur_operation.success) {
            success_cnt++;
        } else {
            failed_cnt++;
        }
    }

    std::cout << std::string(TABLE_WIDTH, '-') << '\n';
    std::cout << std::string((TABLE_WIDTH - 14) / 2, ' ') << "SYSTEM SUMMARY"
              << '\n';
    std::cout << std::string(TABLE_WIDTH, '-') << '\n';

    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
              << std::setw(SUMMARY_WIDTH) << "Total Operations";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(INCOME_WIDTH) << total_operation_cnt << "\n";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
              << std::setw(SUMMARY_WIDTH) << "Successful Operations";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(INCOME_WIDTH) << success_cnt << '\n';
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
              << std::setw(SUMMARY_WIDTH) << "Failed Operations";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(INCOME_WIDTH) << failed_cnt << '\n';
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
              << std::setw(SUMMARY_WIDTH) << "Total Transactions";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(INCOME_WIDTH) << total_transaction_cnt << "\n\n";

    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
              << std::setw(SUMMARY_WIDTH) << "Total Income";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(INCOME_WIDTH) << formatMoney(total_income) << '\n';
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::left
              << std::setw(SUMMARY_WIDTH) << "Total Expense";
    std::cout << std::string(DIVIDE_WIDTH, ' ') << std::right
              << std::setw(INCOME_WIDTH) << formatMoney(total_expense) << '\n';

    std::cout << std::string(TABLE_WIDTH, '=') << '\n';
}