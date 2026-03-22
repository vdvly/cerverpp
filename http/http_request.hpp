#ifndef HTTP_REQUEST_HPP
#define HTTP_REQUEST_HPP

#include <string>
#include <unordered_map>

class HttpRequest
{
public:
    HttpRequest() = default;
    ~HttpRequest() = default;

    void setMethod(const std::string &method);
    void setPath(const std::string &path);
    void setVersion(const std::string &version);
    void setHeader(const std::string &key, const std::string &value);
    void setBody(const std::string &body);
    void setQueryParam(const std::string &key, const std::string &value);

    const std::string &getMethod() const;
    const std::string &getPath() const;
    const std::string &getVersion() const;
    std::string getHeader(const std::string &key) const;
    const std::string &getBody() const;
    std::string getQueryParam(const std::string &key) const;

    const std::unordered_map<std::string, std::string> &getHeaders() const;
    const std::unordered_map<std::string, std::string> &getQueryParams() const;

private:
    std::string m_method;
    std::string m_path;
    std::string m_version;
    std::string m_body;
    std::unordered_map<std::string, std::string> m_headers;
    std::unordered_map<std::string, std::string> m_queryParams;
};

#endif // HTTP_REQUEST_HPP
