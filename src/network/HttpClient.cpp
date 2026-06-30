#include "HttpClient.h"

#include <cpr/cpr.h>

HttpResponse HttpClient::get(const std::string& url)
{
    auto response = cpr::Get(
        cpr::Url{url}
    );

    HttpResponse httpResponse;

    httpResponse.statusCode = response.status_code;
    httpResponse.body = response.text;

    return httpResponse;
}