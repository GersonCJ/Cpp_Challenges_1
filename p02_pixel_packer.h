//
// Created by gerso on 24/11/2026.
//

#ifndef REVISIONUP10_P02_PIXEL_PACKER_H
#define REVISIONUP10_P02_PIXEL_PACKER_H
#include <cstdint>

namespace P02 {

    inline constexpr std::uint32_t redMask     {0xFF000000};
    inline constexpr std::uint32_t greenMask   {0x00FF0000};
    inline constexpr std::uint32_t blueMask    {0x0000FF00};
    inline constexpr std::uint32_t alphaMask   {0x000000FF};
    inline constexpr std::uint32_t rKiller     {0x00FFFFFF};
    inline constexpr std::uint32_t rsavior     {0xFF000000};
    inline constexpr std::uint32_t gKiller     {0xFF00FFFF};
    inline constexpr std::uint32_t gsavior     {0x00FF0000};
    inline constexpr std::uint32_t bKiller     {0xFFFF00FF};
    inline constexpr std::uint32_t bsavior     {0x0000FF00};
    inline constexpr std::uint32_t alphaKiller {0xFFFFFF00};
    inline constexpr std::uint32_t alphasavior {0x000000FF};

    void run_answer();

    namespace TestFunctions
    {
        void runTests();
    }

}

#endif //REVISIONUP10_P02_PIXEL_PACKER_H
