#include "PaymentApi.h"
#include "HttpClient.h"

#include <sstream>

#include <nlohmann/json.hpp>

using json = nlohmann::json;

PaymentResponse PaymentApi::sale(PaymentType type, float amount) {

    std::stringstream url;

    url << "http://127.0.0.1:19089";

    switch (type) {
        case PaymentType::Visa:
            url << "/visa";
            break;

        case PaymentType::Km:
            url << "/km";
            break;
    }

    url << "?amount=" << amount;

    HttpResponse response = client.get(url.str());

    try{
        json body = json::parse(response.body);

        return {
            body.value("status", "failed"),
            body.value("message", "Unknown error")
        };

    }catch (const std::exception& e)
    {
        return {
            "failed",
            std::string("JSON parse error: ") + e.what()
        };
    }
}
