//
// Created by gerso on 24/11/2026.
//

#include "p02_pixel_packer.h"

#include <bitset>

#include "input.h"
#include <iomanip>
#include <iostream>

namespace
{
    std::uint8_t decToBinaryConversion(int decimal)
    {
        int max_power_2 { 128 };
        std::uint8_t binary_converted_number {};
        int bit_to_shift { 7 };

        while (max_power_2 > 0)
        {
            if (decimal >= max_power_2)
            {
                binary_converted_number |= (1 << bit_to_shift);
                decimal -= max_power_2;
            }
            max_power_2 /= 2;
            bit_to_shift -= 1;
        }
        return binary_converted_number;
    }

    std::uint32_t packDecInHex(int red, int green, int blue, int opacity)
    {
        std::uint32_t redHex { static_cast<std::uint32_t>(decToBinaryConversion(red) << 24) };
        std::uint32_t greenHex { static_cast<std::uint32_t>(decToBinaryConversion(green) << 16) };
        std::uint32_t blueHex { static_cast<std::uint32_t>(decToBinaryConversion(blue) << 8) };
        std::uint32_t alphaHex { decToBinaryConversion(opacity) };

        return redHex | greenHex | blueHex | alphaHex;
    }

    void getChannelInfo(char channel, std::uint32_t hex_value)
    {
        std::uint8_t filtered_channel {};
        char channel_to_print {};
        switch (channel)
        {
        case 'r':
            filtered_channel = static_cast<std::uint8_t>((hex_value & P02::redMask) >> 24);
            channel_to_print = 'R';
            break;
        case 'g':
            filtered_channel = static_cast<std::uint8_t>((hex_value & P02::greenMask) >> 16);
            channel_to_print = 'G';
            break;
        case 'b':
            filtered_channel = static_cast<std::uint8_t>((hex_value & P02::blueMask) >> 8);
            channel_to_print = 'B';
            break;
        case 'a':
            filtered_channel = static_cast<std::uint8_t>(hex_value & P02::alphaMask);
            channel_to_print = 'A';
            break;
        }
        const std::bitset<8> filtered_bin { filtered_channel };
        std::cout << channel_to_print << " = " << std::dec << static_cast<int>(filtered_channel) << " | " << "0x" << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(filtered_channel) << " | " << filtered_bin << '\n';
    }

    std::uint32_t flipRGB(std::uint32_t hex_value)
    {
        // Remove Alpha from the box
        const std::uint32_t rgb_value { hex_value & P02::alphaKiller };
        return (~rgb_value & P02::alphaKiller) | (hex_value & P02::alphasavior);
    }

    std::uint32_t swapRGB(std::uint32_t hex_value)
    {
        const std::uint32_t r { (hex_value & P02::bsavior) << 16 };  // New red, the old blue
        const std::uint32_t b { (hex_value & P02::rsavior) >> 16 };  // New blue, the old red
        const std::uint32_t base_value { hex_value & (P02::rKiller & P02::bKiller) };
        return  base_value | r | b;
    }

    int grayscale(std::uint32_t hex_value)  // Rounded to the nearest
    {
        const double redDot   { static_cast<double>(static_cast<std::uint8_t>((hex_value & P02::redMask) >> 24)) };
        const double greenDot { static_cast<double>(static_cast<std::uint8_t>((hex_value & P02::greenMask) >> 16)) };
        const double blueDot  { static_cast<double>(static_cast<std::uint8_t>((hex_value & P02::blueMask) >> 8)) };
        const double gray { 0.299 * redDot + 0.587 * greenDot + 0.114 * blueDot };
        return (static_cast<int>(gray) + 1) - gray <= 0.5 ? static_cast<int>(gray) + 1 : static_cast<int>(gray);
    }



}

namespace P02
{
    extern const std::string problem_02_statement { "A colour is packed into one std::uint32_t as 0xRRGGBBAA. "
                                                      "Read R, G, B, A (each 0 - 255, validated) and pack them. "
                                                      "Then offer:\n"
                                                      "1. Show the colour in hex\n"
                                                      "2. Extract one channel (user picks R/G/B/A)\n"
                                                      "3. Invert RGB\n"
                                                      "4. Swap red and blue\n"
                                                      "5. Grayscale: gray = 0.299R + 0.587G + 0.114B, "
                                                      "rounded to nearest, written to R, G and B"};

    void run_answer()
    {
        std::cout << "Problem 2 - " << problem_02_statement << '\n';
        std::cout << "Answer:\n";
        std::cout << "Chose a value for R: ";
        const int r { InputFunctions::inputRGB() };
        std::cout << "Chose a value for G: ";
        const int g { InputFunctions::inputRGB() };
        std::cout << "Chose a value for B: ";
        const int b { InputFunctions::inputRGB() };
        std::cout << "Chose a value for A: ";
        const int a { InputFunctions::inputRGB() };
        std::cout << "R G B A: " << r << " " << g << " " << b << " " << a << '\n';
        const std::uint32_t packed { packDecInHex(r, g, b, a) };
        std::cout << "Packed: 0x" << std::hex << std::setw(8) << std::setfill('0') << packed << '\n';
        char channel { InputFunctions::pickChannel() };
        //std::cout << "Channel (r/g/b/a): " << channel << '\n';
        getChannelInfo(channel, packed);
        std::cout << "Inverting RGB value: " << "0x" << std::hex << std::setw(8) << packed << " -> " << "0x" << std::hex << std::setw(8) << std::setfill('0') << flipRGB(packed) << '\n';
        std::cout << "Swap R and B: " << "0x" << std::hex << std::setw(8) << packed << " -> " << "0x" << std::hex << std::setw(8) << std::setfill('0') << swapRGB(packed) << '\n';
        const int gray { grayscale(packed) };
        std::cout << "Grayscale -> " << "0x" << std::hex << std::setw(8) << std::setfill('0') << packDecInHex(gray, gray, gray, a) << '\n';

    }

    namespace TestFunctions
    {
        int testDecToBinConversion()
        {
            if (decToBinaryConversion(255) != 0b11111111)
                return 1;
            if (decToBinaryConversion(128) != 0b10000000)
                return 2;
            if (decToBinaryConversion(7) != 0b00000111)
                return 3;
            return 0;
        }

        int testPackDecInHex()
        {
            if (packDecInHex(0, 0, 255, 255) != 0x0000ffff)
                return 1;
            if (packDecInHex(10, 200, 65, 128) != 0x0ac84180)
                return 2;
            if (packDecInHex(255, 255, 255, 0) != 0xffffff00)
                return 3;
            return 0;
        }

        int testInvertRGB()
        {
            if (flipRGB(0xff8000ff) != 0x007fffff)
                return 1;
            if (flipRGB(0xff8000b3) != 0x007fffb3)
                return 2;
            return 0;
        }

        int testSwapRGB()
        {
            if (swapRGB(0x007fffff) != 0xff7f00ff)
                return 1;
            if (swapRGB(0xa37fb8c1) != 0xb87fa3c1)
                return 2;
            return 0;
        }

        int testGrayscale() {
            if (grayscale(0xff8000ff) != 151)
                return 1;
            if (grayscale(0x140500ff) != 9)
                return 2;
            return 0;
        }

        void runTests()
        {
            std::cout << "Testing decimal to binary conversion - " << testDecToBinConversion() << '\n';
            std::cout << "Testing packing decimal in hex - " << testPackDecInHex() << '\n';
            std::cout << "Testing RGB Inversion - " << testInvertRGB() << '\n';
            std::cout << "Testing RGB Swap - " << testSwapRGB() << '\n';
            std::cout << "Testing GrayScale - " << testGrayscale() << '\n';
        }
    }

}