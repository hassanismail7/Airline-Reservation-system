#include"../inc/PaymentManager.h"

bool PaymentManager::processPayment(const std::string& method, const std::string& details, double amount) {
    if (amount <= 0) {
        std::cout << "Invalid payment amount.\n";
        return false;
    }

    std::cout << "\nProcessing payment of $" << amount << " via " << method << "...\n";

    if (method == "CreditCard" || method == "Cash" || method == "PayPal") {
        std::cout << "Payment successful!\n";
        return true;
    } else {
        std::cout << "Payment failed: Unsupported method.\n";
        return false;
    }
}

bool PaymentManager::processRefund(const std::string& method, double amount) {
    if (amount <= 0) {
        std::cout << "Invalid refund amount.\n";
        return false;
    }

    std::cout << "\nProcessing refund of $" << amount << " via " << method << "...\n";
    std::cout << "Refund completed successfully.\n";
    return true;
}