#include "Server.hpp"
#include <sstream>

// Each request runs through the same parser, permission checks and log as
// the CLI. Record separator and tabs cannot occur in user IDs or ISBNs.
int main() {
    Server server;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream request(line);
        server.run(request);
        if (line == "exit" || line == "quit") {
            break;
        }
        auto& user = server.user();
        std::cout << '\x1e' << user.cur_privilege() << '\t';
        if (!user.isGuest()) {
            std::cout << user.curUserID();
        }
        std::cout << '\t';
        if (user.selectedBookNo() != -1) {
            std::cout << server.book().getISBN(user.selectedBookNo());
        }
        std::cout << '\n' << std::flush;
    }
}
