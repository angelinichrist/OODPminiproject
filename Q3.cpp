#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <regex>

class PasswordAnalyzer {
private:
    std::string password;
    int score;
    double entropy;
    std::vector<std::string> feedback;

    bool hasUppercase() { return std::regex_search(password, std::regex("[A-Z]")); }
    bool hasLowercase() { return std::regex_search(password, std::regex("[a-z]")); }
    bool hasDigit() { return std::regex_search(password, std::regex("[0-9]")); }
    bool hasSpecialChar() { return std::regex_search(password, std::regex("[^a-zA-Z0-9]")); }

    void calculateEntropy() {
        int poolSize = 0;
        if (hasLowercase()) poolSize += 26;
        if (hasUppercase()) poolSize += 26;
        if (hasDigit()) poolSize += 10;
        if (hasSpecialChar()) poolSize += 32;

        if (poolSize > 0) {
            entropy = password.length() * (log2(poolSize));
        }
    }

public:
    PasswordAnalyzer(std::string pass) : password(pass), score(0), entropy(0.0) {}

    void analyze() {
        calculateEntropy();
        feedback.clear();
        score = 0;

        if (password.length() >= 8) {
            score++;
        } else {
            feedback.push_back("Password is too short (minimum 8 characters).");
        }

        if (hasUppercase() && hasLowercase() && hasDigit() && hasSpecialChar()) {
            score++;
        } else {
            feedback.push_back("Include a mix of uppercase, lowercase, numbers, and symbols.");
        }

        std::cout << "\n--- Analysis Results ---" << std::endl;
        std::cout << "Password: " << password << std::endl;
        std::cout << "Entropy: " << entropy << " bits" << std::endl;

        if (score == 2 && entropy > 40) {
            std::cout << "Strength Level: 2 (STRONG)" << std::endl;
        } else if (score >= 1 || entropy > 25) {
            std::cout << "Strength Level: 1 (MEDIUM)" << std::endl;
        } else {
            std::cout << "Strength Level: 0 (WEAK)" << std::endl;
        }

        if (!feedback.empty()) {
            std::cout << "Suggestions:" << std::endl;
            for (const std::string& hint : feedback) {
                std::cout << "- " << hint << std::endl;
            }
        }
    }
};

int main() {
    std::string userInput;
    std::cout << "Enter a password: ";
    std::getline(std::cin, userInput);

    PasswordAnalyzer analyzer(userInput);
    analyzer.analyze();

    return 0;
}
