#ifndef HTTP_RESPONSE_HPP
#define HTTP_RESPONSE_HPP

#include <string>
#include <unordered_map>
#include <sstream>

class HttpResponse
{
public:
    HttpResponse();
    ~HttpResponse() = default;

    void setStatus(int code, const std::string &message);
    void setHeader(const std::string &key, const std::string &value);
    void setBody(const std::string &body);
    void setVersion(const std::string &version);

    int getStatusCode() const;
    const std::string &getStatusMessage() const;
    std::string getHeader(const std::string &key) const;
    const std::string &getBody() const;

    std::string toString() const;

    // Common response factories
    static HttpResponse ok(const std::string &body = "", const std::string &contentType = "text/plain");
    static HttpResponse notFound(const std::string &message = "Not Found");
    static HttpResponse badRequest(const std::string &message = "Bad Request");
    static HttpResponse internalError(const std::string &message = "Internal Server Error");
    static HttpResponse redirect(const std::string &location, int code = 302);

private:
    std::string m_version;
    int m_statusCode;
    std::string m_statusMessage;
    std::string m_body;
    std::unordered_map<std::string, std::string> m_headers;
};

// Inline implementations
inline HttpResponse::HttpResponse()
    : m_version("HTTP/1.1"), m_statusCode(200), m_statusMessage("OK")
{
    m_headers["Server"] = "Cerver++/1.0";
    m_headers["Connection"] = "close";
}

inline void HttpResponse::setStatus(int code, const std::string &message)
{
    m_statusCode = code;
    m_statusMessage = message;
}

inline void HttpResponse::setHeader(const std::string &key, const std::string &value)
{
    m_headers[key] = value;
}

inline void HttpResponse::setBody(const std::string &body)
{
    m_body = body;
    m_headers["Content-Length"] = std::to_string(body.length());
}

inline void HttpResponse::setVersion(const std::string &version)
{
    m_version = version;
}

inline int HttpResponse::getStatusCode() const
{
    return m_statusCode;
}

inline const std::string &HttpResponse::getStatusMessage() const
{
    return m_statusMessage;
}

inline std::string HttpResponse::getHeader(const std::string &key) const
{
    auto it = m_headers.find(key);
    return it != m_headers.end() ? it->second : "";
}

inline const std::string &HttpResponse::getBody() const
{
    return m_body;
}

inline std::string HttpResponse::toString() const
{
    std::ostringstream oss;
    oss << m_version << " " << m_statusCode << " " << m_statusMessage << "\r\n";

    for (const auto &[key, value] : m_headers)
    {
        oss << key << ": " << value << "\r\n";
    }

    oss << "\r\n"
        << m_body;
    return oss.str();
}

inline HttpResponse HttpResponse::ok(const std::string &body, const std::string &contentType)
{
    HttpResponse res;
    res.setStatus(200, "OK");
    res.setHeader("Content-Type", contentType);
    res.setBody(body);
    return res;
}

inline HttpResponse HttpResponse::notFound(const std::string &message)
{
    HttpResponse res;
    res.setStatus(404, "Not Found");
    res.setHeader("Content-Type", "text/plain");
    res.setBody(message);
    return res;
}

inline HttpResponse HttpResponse::badRequest(const std::string &message)
{
    HttpResponse res;
    res.setStatus(400, "Bad Request");
    res.setHeader("Content-Type", "text/plain");
    res.setBody(message);
    return res;
}

inline HttpResponse HttpResponse::internalError(const std::string &message)
{
    HttpResponse res;
    res.setStatus(500, "Internal Server Error");
    res.setHeader("Content-Type", "text/plain");
    res.setBody(message);
    return res;
}

inline HttpResponse HttpResponse::redirect(const std::string &location, int code)
{
    HttpResponse res;
    res.setStatus(code, code == 301 ? "Moved Permanently" : "Found");
    res.setHeader("Location", location);
    return res;
}

#endif // HTTP_RESPONSE_HPP
