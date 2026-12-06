#include <iostream>
#include <fstream>
#include <filesystem>
#include "cartridge.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Invalid number of arguments (need 2)" << std::endl;
        return 1;
    }

    const std::filesystem::path path{argv[1]};

    // open the file and do error checking
    std::ifstream file{path, std::ios::binary};
    if (!file) {
        std::cerr << "Could not open " << path << '\n';
        return 1;
    }
		
    // it's also common to use Auto type
    std::uintmax_t size;
    try {
        size = std::filesystem::file_size(path);
    } catch (
        std::filesystem::filesystem_error& e
    ) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    
    std::vector<uint8_t> buffer(size);
    // .data() is a method in a vector that gives read only access
		
    // arguments: the destination, 
    file.read(reinterpret_cast<char*>(buffer.data()), static_cast<std::streamsize>(size));
    if (!file) {
        std::cerr << "Only read " << file.gcount() << " bytes\n";
        return 1;
    }
    // declare the nes instance
    Cartridge cartridge;

    bool parse_success = cartridge.parse_header(buffer);

    if (!parse_success) {
        return 1;
    }

    return 0;
}