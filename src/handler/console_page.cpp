#include "handler/console_page.h"

#include <string>
#include <string_view>

#include "generated/console_page.html.inc"
#include "handler/settings.h"

namespace console_page {
namespace {

constexpr std::string_view kDashboardNavPlaceholder =
    "<!-- SCE_DASHBOARD_LINK -->";
constexpr std::string_view kDashboardFooterPlaceholder =
    "<!-- SCE_DASHBOARD_FOOTER_LINK -->";

const std::string kDashboardNavLink = R"html(
        <a href="/dashboard" data-lang="zh">统计面板</a>
        <a href="/dashboard" data-lang="en">Dashboard</a>)html";
const std::string kDashboardFooterLink = R"html(
        <a href="/dashboard"><span data-lang="zh">统计面板</span><span data-lang="en">Dashboard</span></a>)html";

void replaceAll(std::string &value, std::string_view needle,
                std::string_view replacement) {
  std::size_t position = 0;
  while ((position = value.find(needle, position)) != std::string::npos) {
    value.replace(position, needle.size(), replacement);
    position += replacement.size();
  }
}

void setPageHeaders(Response &response) {
  response.headers["Cache-Control"] =
      "no-store, no-cache, must-revalidate, proxy-revalidate, max-age=0, "
      "s-maxage=0";
  response.headers["Pragma"] = "no-cache";
  response.headers["Expires"] = "0";
  response.headers["Surrogate-Control"] = "no-store";
  response.headers["X-Accel-Expires"] = "0";
  response.headers["X-Robots-Tag"] =
      "noindex, nofollow, noarchive, nosnippet, noimageindex";
}

std::string renderPage() {
  std::string html(
      reinterpret_cast<const char *>(console_resource::kConsoleHtml),
      sizeof(console_resource::kConsoleHtml));
  const std::string_view nav = global.statisticsEnabled
                                   ? std::string_view(kDashboardNavLink)
                                   : std::string_view();
  const std::string_view footer = global.statisticsEnabled
                                      ? std::string_view(kDashboardFooterLink)
                                      : std::string_view();
  replaceAll(html, kDashboardNavPlaceholder, nav);
  replaceAll(html, kDashboardFooterPlaceholder, footer);
  return html;
}

} // namespace

std::string page(Request &, Response &response) {
  setPageHeaders(response);
  return renderPage();
}

std::string redirectToSlash(Request &, Response &response) {
  setPageHeaders(response);
  response.status_code = 301;
  response.headers["Location"] = "/console/";
  return {};
}

} // namespace console_page
