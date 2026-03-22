#include "router.hpp"
#include "../utils/logger.hpp"

void Router::get(const std::string &path, RouteHandler handler)
{
    addRoute("GET", path, handler);
}

void Router::post(const std::string &path, RouteHandler handler)
{
    addRoute("POST", path, handler);
}

void Router::put(const std::string &path, RouteHandler handler)
{
    addRoute("PUT", path, handler);
}

void Router::del(const std::string &path, RouteHandler handler)
{
    addRoute("DELETE", path, handler);
}

void Router::patch(const std::string &path, RouteHandler handler)
{
    addRoute("PATCH", path, handler);
}

void Router::addRoute(const std::string &method, const std::string &path, RouteHandler handler)
{
    Route route;
    route.method = method;
    route.pattern = path;

    auto [regex, paramNames] = compilePattern(path);
    route.regex = regex;
    route.paramNames = paramNames;
    route.handler = handler;

    m_routes.push_back(std::move(route));
    Logger::getInstance().debug("Route added: " + method + " " + path);
}

HttpResponse Router::route(const HttpRequest &request)
{
    const std::string &method = request.getMethod();
    const std::string &path = request.getPath();

    for (const auto &route : m_routes)
    {
        if (route.method != method)
        {
            continue;
        }

        std::unordered_map<std::string, std::string> params;
        if (matchRoute(route, path, params))
        {
            // TODO: Pass params to handler via modified request
            return route.handler(request);
        }
    }

    // Not found
    if (m_notFoundHandler)
    {
        return m_notFoundHandler(request);
    }

    return HttpResponse::notFound("Resource not found: " + path);
}

void Router::setNotFoundHandler(RouteHandler handler)
{
    m_notFoundHandler = handler;
}

std::pair<std::regex, std::vector<std::string>> Router::compilePattern(const std::string &pattern)
{
    std::vector<std::string> paramNames;
    std::string regexPattern;

    size_t i = 0;
    while (i < pattern.length())
    {
        if (pattern[i] == ':')
        {
            // Parameter
            size_t start = ++i;
            while (i < pattern.length() && (std::isalnum(pattern[i]) || pattern[i] == '_'))
            {
                ++i;
            }
            std::string paramName = pattern.substr(start, i - start);
            paramNames.push_back(paramName);
            regexPattern += "([^/]+)";
        }
        else if (pattern[i] == '*')
        {
            // Wildcard
            regexPattern += ".*";
            ++i;
        }
        else
        {
            // Escape special regex characters
            if (std::string("^$.|?+()[]{}\\").find(pattern[i]) != std::string::npos)
            {
                regexPattern += '\\';
            }
            regexPattern += pattern[i];
            ++i;
        }
    }

    regexPattern = "^" + regexPattern + "$";
    return {std::regex(regexPattern), paramNames};
}

bool Router::matchRoute(const Route &route, const std::string &path,
                        std::unordered_map<std::string, std::string> &params)
{
    std::smatch match;
    if (std::regex_match(path, match, route.regex))
    {
        for (size_t i = 0; i < route.paramNames.size() && i + 1 < match.size(); ++i)
        {
            params[route.paramNames[i]] = match[i + 1].str();
        }
        return true;
    }
    return false;
}
