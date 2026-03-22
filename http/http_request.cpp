#include "http_request.hpp"

void HttpRequest::setMethod(const std::string &method)
{
    m_method = method;
}

void HttpRequest::setPath(const std::string &path)
{
    m_path = path;
}

void HttpRequest::setVersion(const std::string &version)
{
    m_version = version;
}

void HttpRequest::setHeader(const std::string &key, const std::string &value)
{
    m_headers[key] = value;
}

void HttpRequest::setBody(const std::string &body)
{
    m_body = body;
}

void HttpRequest::setQueryParam(const std::string &key, const std::string &value)
{
    m_queryParams[key] = value;
}

const std::string &HttpRequest::getMethod() const
{
    return m_method;
}

const std::string &HttpRequest::getPath() const
{
    return m_path;
}

const std::string &HttpRequest::getVersion() const
{
    return m_version;
}

std::string HttpRequest::getHeader(const std::string &key) const
{
    auto it = m_headers.find(key);
    return it != m_headers.end() ? it->second : "";
}

const std::string &HttpRequest::getBody() const
{
    return m_body;
}

std::string HttpRequest::getQueryParam(const std::string &key) const
{
    auto it = m_queryParams.find(key);
    return it != m_queryParams.end() ? it->second : "";
}

const std::unordered_map<std::string, std::string> &HttpRequest::getHeaders() const
{
    return m_headers;
}

const std::unordered_map<std::string, std::string> &HttpRequest::getQueryParams() const
{
    return m_queryParams;
}
