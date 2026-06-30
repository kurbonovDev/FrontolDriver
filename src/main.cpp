#include <iostream>

#include "service/PaymentService.h"

#include <limits>

int main()
{
    PaymentService payment;

    while (true)
    {
        std::cout << "\n=========================\n";
        std::cout << " Frontol Driver Test\n";
        std::cout << "=========================\n";
        std::cout << "1. KM Payment\n";
        std::cout << "2. Visa Payment\n";
        std::cout << "0. Exit\n\n";

        std::cout << "Select: ";

        int choice;
        std::cin >> choice;

        if (!std::cin)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
            break;


        PaymentResponse response;

        switch (choice)
        {
            case 1:
                response = payment.km(0.01);
                break;

            case 2:
                response = payment.visa(0.01);
                break;

            default:
                std::cout << "Unknown command\n";
                continue;
        }

        std::cout << "\n------------ Result ------------\n";
        std::cout << "Status  : " << response.status << '\n';
        std::cout << "Message : " << response.message << '\n';
        std::cout << "--------------------------------\n";
    }

    return 0;
}