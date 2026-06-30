#include "PaymentService.h"

PaymentResponse PaymentService::visa(float amount)
{
    return api.sale(PaymentType::Visa, amount);
}

PaymentResponse PaymentService::km(float amount)
{
    return api.sale(PaymentType::Km, amount);
}