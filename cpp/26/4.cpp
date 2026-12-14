#include <cstdint>
#include <iostream>
#include <string>
#include <string_view>
#include <stdexcept>

constexpr char WILDCARD = '?';

std::uint32_t MinPrintCost(std::string_view barcode)
{
    for (std::uint32_t t = 0; t < barcode.size(); t++)
    {
        auto l = t + 1;
        bool valid = true;
    
        for (auto i = 0; i <= t; i += 1)
        {
            char curForm = barcode[i];

            for (auto k = l; i + k < barcode.size(); k += l)
            {
                if (curForm != barcode[i + k])
                {
                    if (curForm == WILDCARD)
                    {
                        curForm = barcode[i + k];
                        continue;
                    }

                    if (barcode[i + k] == WILDCARD)
                    {
                        continue;
                    }

                    valid = false;
                    break;
                }
            }

            if (!valid)
            {
                break;
            }
        }

        if (valid)
        {
            return l;
        }
    }

    throw std::runtime_error("something's wrong");
}

int main()
{
    std::uint32_t total = 0;

    // 4A

    // std::string barcode;
    // while (std::cin >> barcode)
    // {
    //     total += MinPrintCost(barcode);
    // }

    // 4B

    std::string barcode = "";

    std::string chunk;
    while (std::cin >> chunk)
    {
        barcode += chunk;
    }

    std::cout << MinPrintCost(barcode) << "\n";
}
