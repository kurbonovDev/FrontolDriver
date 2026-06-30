#pragma once

#include "../model/PaymentResponse.h"
#include "../network/PaymentApi.h"

class PaymentService
{
public:

    PaymentResponse visa(float amount);

    PaymentResponse km(float amount);

private:

    PaymentApi api;
};