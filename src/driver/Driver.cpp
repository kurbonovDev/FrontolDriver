#include "Driver.h"

#include "../service/PaymentService.h"

#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace
{

    const char* executeSale(PaymentType type, double amount)
    {
        static std::string responseJson;

        PaymentService paymentService;

        PaymentResponse response;

        switch (type)
        {
            case PaymentType::Km:
                response = paymentService.km(amount);
                break;

            case PaymentType::Visa:
                response = paymentService.visa(amount);
                break;
        }

        json body;

        body["status"] = response.status;
        body["message"] = response.message;

        responseJson = body.dump();

        return responseJson.c_str();
    }

}

extern "C"
DRIVER_API const char* KmSale(double amount)
{
    return executeSale(PaymentType::Km, amount);
}

extern "C"
DRIVER_API const char* VisaSale(double amount)
{
    return executeSale(PaymentType::Visa, amount);
}