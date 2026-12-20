#include "WTXAuthentication.hpp"
#include <iostream>
#include <thread>
#include <chrono>

int main() {
    WTX::Auth WTX("", "WTX-", "1.0");

    WTX.Init();


    while (!WTX.Initialized()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    std::cout << "WTX SDK Initialized!\n";


    std::string username, password;

    std::cout << "Enter username: ";
    std::cin >> username;

    std::cout << "Enter password: ";
    std::cin >> password;

    std::cout << "\nLogging in...\n";
    WTX::Auth::LoginResult loginResult = WTX.Login(username, password);

    if (loginResult.Success) {
        std::cout << "\n=== LOGIN SUCCESSFUL ===\n";
        std::cout << "Welcome, " << loginResult.User.Username << "!\n";
        std::cout << "Subscription: " << loginResult.User.Subscription << "\n";
        std::cout << "Expiry: " << loginResult.User.Expiry << "\n";
        std::cout << "Message: " << loginResult.Message << "\n\n";

        if (WTX.LoggedIn()) {
            std::cout << "User is logged in!\n";
        }
        if (WTX.RefreshVariables()) {
            std::cout << "Variables refreshed successfully!\n";
            std::cout << "Response: " << WTX.Response() << "\n\n";
        }
        else {
            std::cout << "Failed to refresh variables\n";
        }

        std::cout << "\n=== APPLICATION VARIABLES ===\n";
   
        std::cout << "Test Api: " << WTX["testing_variable"] << "\n\n";


        std::cout << "Response: " << WTX.Response() << "\n\n";
       
     
    }
    else {
        std::cout << "\n=== LOGIN FAILED ===\n";
        std::cout << "Error: " << loginResult.Message << "\n";
        std::cout << "WTX Response: " << WTX.Response() << "\n";
    }



    std::cout << "\n=== REGISTRATION TEST ===\n";
    std::string regUser, regPass, licenseKey;

    std::cout << "Enter new username: ";
    std::cin >> regUser;

    std::cout << "Enter new password: ";
    std::cin >> regPass;

    std::cout << "Enter license key: ";
    std::cin >> licenseKey;

    WTX::Auth::RegisterResult regResult = WTX.Register(regUser, regPass, licenseKey);

    if (regResult.Success) {
        std::cout << "Registration successful!\n";
        std::cout << "Message: " << regResult.Message << "\n";
    } else {
        std::cout << "Registration failed!\n";
        std::cout << "Error: " << regResult.Message << "\n";
    }

    std::cout << "\n=== APPLICATION STATUS ===\n";
    std::cout << "Initialized: " << (WTX.Initialized() ? "Yes" : "No") << "\n";
    std::cout << "Logged In: " << (WTX.LoggedIn() ? "Yes" : "No") << "\n";
    std::cout << "Active: " << (WTX.Active() ? "Yes" : "No") << "\n";

    std::cout << "\nPress Enter to exit...";
    std::cin.ignore();
    std::cin.get();

    return 0;

}
