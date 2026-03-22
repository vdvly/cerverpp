#ifndef ROUTER_HPP
#define ROUTER_HPP

#include "../http/http_request.hpp"
#include "../http/http_response.hpp"

#include <functional>
#include <string>
#include <vector>
#include <unordered_map>
#include <regex>

using RouteHandler = std::function<HttpResponse(const HttpRequest &)>;

struct Route
{
    std::string method;
    std::string pattern;
    std::regex regex;
    std::vector<std::string> paramNames;
    RouteHandler handler;
};

class Router
{
public:
    Router() = default;
    ~Router() = default;

    void get(const std::string &path, RouteHandler handler);
    void post(const std::string &path, RouteHandler handler);
    void put(const std::string &path, RouteHandler handler);
    void del(const std::string &path, RouteHandler handler);
    void patch(const std::string &path, RouteHandler handler);

    void addRoute(const std::string &method, const std::string &path, RouteHandler handler);

    HttpResponse route(const HttpRequest &request);

    void setNotFoundHandler(RouteHandler handler);

private:
    std::pair<std::regex, std::vector<std::string>> compilePattern(const std::string &pattern);
    bool matchRoute(const Route &route, const std::string &path, std::unordered_map<std::string, std::string> &params);

    std::vector<Route> m_routes;
    RouteHandler m_notFoundHandler;
};

#endif // ROUTER_HPP
