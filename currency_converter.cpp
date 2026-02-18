
#include <iostream>
#include <map>
#include <string>
#include <iomanip>

class CurrencyConverter {
private:
    std::map<std::string, double> rates;
    
public:
    CurrencyConverter() {
        rates["USD"] = 1.0;
        rates["EUR"] = 0.85;
        rates["GBP"] = 0.73;
        rates["JPY"] = 110.0;
        rates["CAD"] = 1.25;
        rates["AUD"] = 1.35;
        rates["CHF"] = 0.92;
        rates["CNY"] = 6.45;
    }
    
    void displayRates() {
        std::cout << "\n=== Exchange Rates (vs USD) ===\n";
        for(auto& [currency, rate] : rates) {
            std::cout << currency << ": " << std::fixed 
                      << std::setprecision(4) << rate << "\n";
        }
    }
    
    double convert(double amount, std::string from, std::string to) {
        if(rates.find(from) == rates.end() || rates.find(to) == rates.end()) {
            std::cout << "Invalid currency!\n";
            return 0;
        }
        
        // Convert to USD first, then to target
        double inUSD = amount / rates[from];
        return inUSD * rates[to];
    }
    
    void addCurrency(std::string code, double rateToUSD) {
        rates[code] = rateToUSD;
        std::cout << "Added " << code << " with rate " << rateToUSD << "\n";
    }
    
    void convertAndDisplay(double amount, std::string from, std::string to) {
        double result = convert(amount, from, to);
        std::cout << amount << " " << from << " = " 
                  << std::fixed << std::setprecision(2) 
                  << result << " " << to << "\n";
    }
};

int main() {
    CurrencyConverter converter;
    converter.displayRates();
    std::cout << "\n";
    converter.convertAndDisplay(100, "USD", "EUR");
    converter.convertAndDisplay(100, "EUR", "GBP");
    converter.convertAndDisplay(1000, "JPY", "USD");
    return 0;
}
