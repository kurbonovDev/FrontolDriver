#pragma once

#include "HttpClient.h"
#include "../model/PaymentResponse.h"
#include "../model/PaymentType.h"

class PaymentApi {
public:
    PaymentResponse sale(PaymentType type, float amount);

private:
    HttpClient client;
};
