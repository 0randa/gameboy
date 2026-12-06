#include "cartridge.h"
#include <algorithm>
#include <filesystem>
#include <vector>
#include <iostream>
#include <iomanip>

bool Cartridge::parse_header(const std::vector<uint8_t>& buffer) {

    // just look through the first 16 bytes
    const size_t limit = std::min<size_t>(16, buffer.size());

    // todo: make 16 a constant maybe
    if (limit < 16) {
        std::cerr << "buffer size less than 16" << '\n';
        return false;
    }

    // check the first four bytes, it should be "N", "E", "S", EOF

    /**
     * approaches: 
     * 1: could just manually compare every index
     * 2: we create an array like [N, E, S, EOF], then compare it with a slice of our buffer.
     * slice = buffer[:4]
     * array = [N, E, S, EOF]
     * 
     * if slice != array: return False
     */


    // * note: \x1a is MS-DOS EOF ascii
    std::array<char, 4> magic_header = {'N', 'E', 'S', '\x1a'};


    for (size_t i = 0; i < 4; ++i) {
        if (buffer[i] != static_cast<uint8_t>(magic_header[i])) {
            std::cerr << "invalid file format" << '\n';
            return false;
        }
    }
    // for (size_t i = 0; i < limit; ++i) {
    //     std::cout << std::hex << std::setfill('0') << std::setw(2) << static_cast<unsigned>(buffer[i]) << '\n';
    // }
    constexpr int kb_size = 1024;

    std::size_t prg_rom_size = buffer[4];
    std::size_t chr_rom_size = buffer[5];
    
    this->prg_rom_size = 16 * prg_rom_size * kb_size;
    this->chr_rom_size = 8 * chr_rom_size * kb_size;
    
    std::cout << "program size: " << this->prg_rom_size << std::endl;
    std::cout << "visual tile size: " << this->chr_rom_size << std::endl;

    /**
     * top 4 bits is the lower nymble of the mapper number
     * there's also a trainer bit, which will siginify if an extra 512 bytes sit between the header and PRG ROM
     */
    uint8_t flags6 = buffer[6];

    // flags6 = 76543210

    // so our mask is 11110000
    // we care about 7654
    // lower nymble = (flags6 & 11110000) >> 4

    uint8_t mask = 0xF0;

    uint8_t lower_nymble =(mask & flags6) >> 4;
    
    /**
     * rn we only care about the high half of the mapper number
     */
    uint8_t flags7 = buffer[7];

    // flags7 = 76543210
    // mask = 11110000

    uint8_t higher_nymble = flags7 & mask;

    // * when u want to print uint8_t, u need to type cast it.
    uint8_t combined = higher_nymble | lower_nymble;

    this->mapper = combined;

    std::cout << "mapper: ";
    std::cout << static_cast<unsigned int>(combined) << '\n';
    // }

    // todo: add functionality to the other header components later

    return true;
}
