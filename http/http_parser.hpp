#ifndef HTTP_PARSER_HPP
#define HTTP_PARSER_HPP

#include "http_request.hpp"
#include <string>

class HttpParser
{
public:
    HttpParser() = default;
    ~HttpParser() = default;

    HttpRequest parse(const std::string &rawRequest);

private:
    void parseRequestLine(const std::string &line, HttpRequest &request);
    void parseHeader(const std::string &line, HttpRequest &request);
    void parseQueryString(const std::string &queryString, HttpRequest &request);
    std::string urlDecode(const std::string &encoded);
    std::string trim(const std::string &str);
};

#endif // HTTP_PARSER_HPP
