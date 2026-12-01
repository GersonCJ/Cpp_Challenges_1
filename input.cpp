//
// Created by gerso on 24/11/2026.
//

#include "input.h"
#include <limits>   // for std::numeric_limits
#include <iostream>

namespace {

    void ignoreLine()
    {
        // ignore everything up to and including next \n
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    bool clearFailedExtraction()  // returns true if extraction failed, false otherwise
    {
        // Check for failed extraction
        if (!std::cin)                   // If the previous extraction failed
        {
            if (std::cin.eof())          // If the user entered an EOF
            {
                std::exit(0);       // Shut down the program now
            }

            // Lets handle the failure
            std::cin.clear();            // Puts us back in 'normal' operation mode
            ignoreLine();                // And remove the bad input

            return true;
        }
        ignoreLine();                    // Clear if additional input after good input
        return false;
    }

}

namespace InputFunctions {

    int chooseNumber() {

        while (true) {
            std::cout << "\nChoose the corresponding number of the problem you want to see the solution for.\n";
            std::cout << "1. Problem 1 - Digit Surgeon;\n";
            std::cout << "2. Problem 2 - Pixel Packer;\n";
            std::cout << "3. Problem 3 - Two-Way Guesser;\n";
            std::cout << "4. Problem 4 - Precedence Without a Stack;\n";
            std::cout << "5. Problem 5 - Calendar Engine;\n";
            std::cout << "6. Problem 6 - Base Forge;\n";
            std::cout << "7. Problem 7 - Pi by Brute Force and by Chance;\n";
            std::cout << "8. Problem 8 - Word Stream Analyzer;\n";
            std::cout << "9. Problem 9 - The Vault;\n";
            std::cout << "10. Problem 10 - Nim, Played Perfectly;\n";
            std::cout << "Or press 0 to quit.\n";

            int problem_number {};
            std::cin >> problem_number;

            if (!clearFailedExtraction() && (problem_number >= 0 && problem_number <= 10))
                return problem_number;   // If extraction has not failed and op between 0 and 10 inclusive

            std::cout << "Make sure to chose a number from 0 to 10\n";
        }

    };

    std::int64_t input_64()
    {
        std::int64_t choice {};

        while (true)
        {
            std::cout << "Enter a number from -9'223'372'036'854'775'808 to 9'223'372'036'854'775'807:\n";
            std::cin >> choice;

            if (!clearFailedExtraction())
                break;

            std::cout << "The number you entered is invalid. Please enter a number within the specified renge.\n";

        }
        return choice;
    };

    int inputRGB()
    {
        int choice {};

        while (true)
        {
            std::cout << "Enter a number from 0 to 255:\n";
            std::cin >> choice;

            if (!clearFailedExtraction())
                break;

            std::cout << "The number you entered is invalid. Please enter a number within the specified renge.\n";

        }
        return choice;
    }

    char pickChannel()
    {
        char channel {};
        while (true)
        {
            std::cout << "Pick a channel (r/g/b/a):";
            std::cin >> channel;

            if (clearFailedExtraction())
                continue;

            switch (channel)
            {
                case 'r':
                case 'g':
                case 'b':
                case 'a':
                    return channel;
                default:
                    std::cout << "The character you entered is invalid. Please enter r,g,b, or a.\n";
            }
        }
    }

}