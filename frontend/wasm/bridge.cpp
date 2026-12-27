#include "Server.hpp"
#include <emscripten/emscripten.h>
#include <sstream>
#include <string_view>

static_assert(sizeof(size_t) == 8, "Bookstore requires 64-bit amounts");

// UsersManager keeps the login stack across requests. Scope Server to one
// command so its fstreams close before the caller synchronizes IndexedDB.
extern "C" EMSCRIPTEN_KEEPALIVE const char* bookstore_command(const char* line) {
    static std::string reply;
    Server server;
    std::istringstream request(line);
    std::ostringstream output;
    auto* previous = std::cout.rdbuf(output.rdbuf());
    server.run(request);
    std::cout.rdbuf(previous);

    auto& user = server.user();
    if (std::string_view(line) == "exit" || std::string_view(line) == "quit") {
        while (!user.isGuest()) {
            user.logout();
        }
    }
    output << '\x1e' << user.cur_privilege() << '\t';
    if (!user.isGuest()) {
        output << user.curUserID();
    }
    output << '\t';
    if (user.selectedBookNo() != -1) {
        output << server.book().getISBN(user.selectedBookNo());
    }
    reply = output.str();
    return reply.c_str();
}
