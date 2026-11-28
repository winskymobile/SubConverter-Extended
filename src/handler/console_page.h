#ifndef CONSOLE_PAGE_H_INCLUDED
#define CONSOLE_PAGE_H_INCLUDED

#include <string>

#include "server/webserver.h"

namespace console_page {

std::string page(Request &request, Response &response);
std::string redirectToSlash(Request &request, Response &response);

} // namespace console_page

#endif // CONSOLE_PAGE_H_INCLUDED
