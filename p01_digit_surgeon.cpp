//
// Created by gerso on 24/11/2026.
//

#include "p01_digit_surgeon.h"
#include "input.h"
#include <cmath>
#include <cstdint>
#include <string>
#include <iostream>

namespace
{
    int countDigit(std::int64_t value)
    {
        int digits { 1 };
        while (value >= 10 || value <= -10)
        {
            value /= 10;
            digits += 1;
        }
        return digits;
    }

    std::int64_t auxiliaryPowFunction(int digits)
    {
        std::int64_t power{ 1 };
        while (digits > 1)
        {
            power *= 10;
            digits -= 1;
        }
        return power;
    }

    int sumDigits(std::int64_t value, int digits)
    {
        int sum {};
        std::int64_t max_power { auxiliaryPowFunction(digits) };
        while (true)
        {
            if ((value >= 0 && value < 10) || (value > -10 && value <= 0))
            {
                sum += static_cast<int>(value);
                break;
            }

            sum += static_cast<int>(value / max_power);
            value %= max_power;
            max_power /= 10;
        }

        return abs(sum);
    }

    bool overflowSum(std::int64_t value1, std::int64_t value2)
    {
        std::int64_t const overflow_limit_control { value1 < 0 ? (-9'223'372'036'854'775'807 - 1) / 2 : 9'223'372'036'854'775'807 / 2 };  // qc
        int overflow_limit_mod { static_cast<int>(overflow_limit_control % 2) };  // remainder c (Z)
        std::int64_t value1_comp { value1 / 2 };                                  // qa (Z)
        int value1_mod { static_cast<int>(value1 % 2) };                          // remainder a (Z)
        std::int64_t value2_comp { value2 / 2 };                                  // qb (z)
        int value2_mod { static_cast<int>(value2 % 2) };                          // remainder b (Z)

        if (overflow_limit_control > 0) {
            if (value1_comp + value2_comp != overflow_limit_control)
                return value1_comp + value2_comp > overflow_limit_control;  // qa + qb > qc -> Overflow

            return value1_mod + value2_mod > overflow_limit_mod;            // ra + rb > rc -> overflow
        }
        if (value1_comp + value2_comp != overflow_limit_control)
            return value1_comp + value2_comp < overflow_limit_control;      // -qa + -qb < -qc -> Overflow

        return value1_mod + value2_mod < overflow_limit_mod;                // -ra + -rb < -rc -> overflow
    }

    std::int64_t reverseDigits(std::int64_t value, int digits)
    {
        std::int64_t reversed {};
        const std::int64_t max_power { auxiliaryPowFunction(digits) };
        std::int64_t min_power { 1 };

        while (true)
        {
            std::int64_t digit_times_min_power = (value / (max_power / min_power)) * min_power;
            if (!overflowSum(digit_times_min_power, reversed))
            {
                if (min_power == max_power)
                {
                    reversed += value * max_power;
                    break;
                }

                reversed += (value / (max_power / min_power)) * min_power;
                value %= max_power / min_power;
                min_power *= 10;
            }
            else
                return 0;  // Later we do the following check: If digits of reverse != digits of value (overflow !)
        }
        return reversed;
    }

}

namespace P01
{

    extern const std::string problem_01_statement { "Digit Surgeon\nRead a std::int64_t (any value in range).\n"
                                                      "Using only arithmetic (no strings), "
                                                      "print:\nthe digit count,\n"
                                                      "the digit sum,\n"
                                                      "the reversed number (sign kept),\n"
                                                      "and whether it's a palindrome.\n"};

    void run_answer()
    {
        std::cout << "Problem 1 - " << problem_01_statement << '\n';
        std::cout << "Answer:\n";
        const std::int64_t chosen_number { InputFunctions::input_64() };
        const int digits { countDigit(chosen_number) };
        const int sum { sumDigits(chosen_number, digits) };
        const std::int64_t reversed_number { reverseDigits(chosen_number, digits) };
        std::cout << "Number: " << chosen_number << '\n';
        std::cout << "Digits: " << digits << " | " << "Sum: " << sum << " | " << "Reversed: ";
        if (digits != countDigit(reversed_number))  // Check if reversed number overflowed
            std::cout << "reversal overflows";
        else
            std::cout << reversed_number;
        std::cout << " | " << "Palindrome: " << (chosen_number == reversed_number ? "yes" : "no");
    }

    namespace TestFunctions {

        int testCountDigits()
        {
            if (countDigit(2500) != 4)
                return 1;
            if (countDigit(-9'223'372'036'854'775'807 - 1) != 19)
                return 2;
            if (countDigit(9'223'372'036'854'775'807) != 19)
                return 3;
            if (countDigit(0) != 1)
                return 4;
            return 0;
        }

        int testPow()
        {
            if (auxiliaryPowFunction(4) != 1000)
                return 1;
            if (auxiliaryPowFunction(1) != 1)
                return 2;
            if (auxiliaryPowFunction(6) != 100'000)
                return 3;
            return 0;
        }

        int testSumDigits()
        {
            if (sumDigits(2500, 4) != 7)
                return 1;
            if (sumDigits(0, 1) != 0)
                return 2;
            if (sumDigits(-9'223'372'036'854'775'807 - 1, 19) != 89)
                return 3;
            return 0;
        }

        int testReverseDigits()
        {
            if (reverseDigits(7'085'774'586'302'733'229, 19) != 9'223'372'036'854'775'807)
                return 1;
            if (reverseDigits(8'085'774'586'302'733'229, 19) != 0)
                return 2;
            if (reverseDigits(-8'085'774'586'302'733'229, 19) != -9'223'372'036'854'775'807 - 1)
                return 3;
            if (reverseDigits(-9'085'774'586'302'733'229, 19) != 0)
                return 4;
            if (reverseDigits(0, 1) != 0)
                return 5;
            return 0;
        }

        void runTests()
        {
            std::cout << "Testing CountDigits - " << testCountDigits() << '\n';
            std::cout << "Testing Pow function - " << testPow() << '\n';
            std::cout << "Testing SumDigits - " << testSumDigits() << '\n';
            std::cout << "Testing ReverseDigits - " << testReverseDigits() << '\n';
        }
    }

}

