#pragma once

#include <string>

#include "../model/HttpResponse.h"

class HttpClient
{
public:

   HttpResponse get(const std::string& url);

};