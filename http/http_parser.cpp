#include "http_parser.hpp"
#include <sstream>
#include <algorithm>

HttpRequest HttpParser::parse(const std::string &rawRequest)
{
    HttpRequest request;
    std::istringstream stream(rawRequest);
    std::string line;

    // Parse request line
    if (std::getline(stream, line))
    {
        line = trim(line);
        if (!line.empty())
        {
            parseRequestLine(line, request);
        }
    }

    // Parse headers
    while (std::getline(stream, line))
    {
        line = trim(line);
        if (line.empty())
        {
            break; // End of headers
        }
        parseHeader(line, request);
    }

    // Parse body
    std::string body;
    while (std::getline(stream, line))
    {
        body += line + "\n";
    }
    if (!body.empty() && body.back() == '\n')
    {
        body.pop_back();
    }
    request.setBody(body);

    return request;
}

void HttpParser::parseRequestLine(const std::string &line, HttpRequest &request)
{
    std::istringstream lineStream(line);
    std::string method, path, version;

    lineStream >> method >> path >> version;

    request.setMethod(method);
    request.setVersion(version);

    // Parse path and query string
    size_t queryPos = path.find('?');
    if (queryPos != std::string::npos)
    {
        std::string queryString = path.substr(queryPos + 1);
        path = path.substr(0, queryPos);
        parseQueryString(queryString, request);
    }

    request.setPath(urlDecode(path));
}

void HttpParser::parseHeader(const std::string &line, HttpRequest &request)
{
    size_t colonPos = line.find(':');
    if (colonPos != std::string::npos)
    {
        std::string key = trim(line.substr(0, colonPos));
        std::string value = trim(line.substr(colonPos + 1));
        request.setHeader(key, value);
    }
}

void HttpParser::parseQueryString(const std::string &queryString, HttpRequest &request)
{
    std::istringstream stream(queryString);
    std::string pair;

    while (std::getline(stream, pair, '&'))
    {
        size_t eqPos = pair.find('=');
        if (eqPos != std::string::npos)
        {
            std::string key = urlDecode(pair.substr(0, eqPos));
            std::string value = urlDecode(pair.substr(eqPos + 1));
            request.setQueryParam(key, value);
        }
        else
        {
            request.setQueryParam(urlDecode(pair), "");
        }
    }
}

std::string HttpParser::urlDecode(const std::string &encoded)
{
    std::string decoded;
    decoded.reserve(encoded.length());

    for (size_t i = 0; i < encoded.length(); ++i)
    {
        if (encoded[i] == '%' && i + 2 < encoded.length())
        {
            int value;
            std::istringstream hex(encoded.substr(i + 1, 2));
            if (hex >> std::hex >> value)
            {
                decoded += static_cast<char>(value);
                i += 2;
            }
            else
            {
                decoded += encoded[i];
            }
        }
        else if (encoded[i] == '+')
        {
            decoded += ' ';
        }
        else
        {
            decoded += encoded[i];
        }
    }

    return decoded;
}

std::string HttpParser::trim(const std::string &str)
{
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == std::string::npos)
    {
        return "";
    }
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}
