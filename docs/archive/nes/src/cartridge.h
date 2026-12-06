#pragma once

#include <string>
#include <vector>
#include <cstdint>

class Cartridge {
private:
    // PRG ROM data
    // CHR ROM data
    uint8_t mapper;
    std::size_t prg_rom_size; /** program size */
    std::size_t chr_rom_size; /** the size of the visual tile art */


public:
    // constructor
    Cartridge() {

    }

    /** Parses the header (first 16 bytes of the file) */
    bool parse_header(const std::vector<uint8_t>& buffer);

    /* loads the PRG ROM data (16384 * x bytes) */
    void load_prg_rom_data(std::ifstream& file);

    /* loads CHR rom data (8192 * y bytes)*/
    void load_chr_rom_data(std::ifstream& file);
};