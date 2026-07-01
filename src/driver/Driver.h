#pragma once

#ifdef _WIN32
#define DRIVER_API __declspec(dllexport)
#else
#define DRIVER_API
#endif

extern "C"
{

DRIVER_API const char* KmSale(float amount);

DRIVER_API const char* VisaSale(float amount);

}