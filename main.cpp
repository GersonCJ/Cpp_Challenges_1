#include <iostream>
#include "input.h"
#include "p01_digit_surgeon.h"
#define PASS

int main() {

    bool exit_loop { false };

    do
    {
        switch (InputFunctions::chooseNumber())
        {
        case 0:
            exit_loop = true;
            break;
            case 1:
            //P01::TestFunctions::runTests();
            P01::run_answer();
            break;
        case 2:
            PASS;
        case 3:
            PASS;
        case 4:
            PASS;
        case 5:
            PASS;
        case 6:
            PASS;
        case 7:
            PASS;
        case 8:
            PASS;
        case 9:
            PASS;
        case 10:
            PASS;
        }

        if (exit_loop)
            break;
    }
    while (true);

    return 0;
}