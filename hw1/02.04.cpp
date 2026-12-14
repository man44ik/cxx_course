#include <vector>
#include <print>

auto find_armstrong_numbers()
{
    std::vector<unsigned short> armstrong_numbers;

    for (unsigned short i = 1; i <= 9; ++i) 
        for (unsigned short j = 0; j <= 9; ++j)
            for (unsigned short k = 0; k <= 9; ++k) 
                if (unsigned short number = 100*i + 10*j + k; 
                    number == (i*i*i + j*j*j + k*k*k)) [[unlikely]]
                    armstrong_numbers.push_back(number);
    
    return armstrong_numbers;
}

int main()
{
    std::vector<unsigned short> armstrong_numbers = find_armstrong_numbers();

    std::println("Armstrog three-digit numbers: ");
    for (const auto& armstrong_number : armstrong_numbers)
        std::println("{}", armstrong_number);
}