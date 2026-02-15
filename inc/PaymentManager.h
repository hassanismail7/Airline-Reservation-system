#pragma once
#include <iostream>
#include<string>

class PaymentManager {
public:
    // Simulate a payment transaction
    static bool processPayment(const std::string& method, const std::string& details, double amount);

    // Simulate a refund transaction
    static bool processRefund(const std::string& method, double amount);
};