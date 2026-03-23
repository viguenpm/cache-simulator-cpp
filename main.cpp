#include "cache_functions.h"
#include <iostream>
#include <exception>
#include <string>

/*
 * - Parses command line arguments
 * - Validates parameters
 * - Initializes cache
 * - Processes memory trace
 * - Prints statistics
 */
int main(int argc, char *argv[]) {
    // Check for correct number of arguments
    if (argc != 7) {
        std::cerr << "Usage: " << argv[0] << " <sets> <blocks-per-set> <block-size> "
             << "<write-allocate|no-write-allocate> <write-through|write-back> <lru|fifo>" << std::endl;
        return 1;
    }

    try {
        // Parse command line arguments
        uint32_t num_sets = std::stoul(argv[1]);
        uint32_t blocks_per_set = std::stoul(argv[2]);
        uint32_t block_size = std::stoul(argv[3]);
        std::string write_allocate = argv[4];
        std::string write_back = argv[5];
        std::string eviction_policy = argv[6];
        
        // Validate all parameters
        if (!validate_parameters(num_sets, blocks_per_set, block_size, 
                               write_allocate, write_back, eviction_policy)) {
            return 1;
        }
        
        // Initialize cache with validated parameters
        Cache cache = initialize_cache(num_sets, blocks_per_set, block_size,
                                     write_allocate == "write-allocate",
                                     write_back == "write-back",
                                     eviction_policy);

        // Process memory trace from standard input
        char operation;
        uint32_t address;
        int ignored;
        while (std::cin >> operation >> std::hex >> address >> ignored) {
            if (operation == 'l') {
                process_load(cache, address);
            } else if (operation == 's') {
                process_store(cache, address);
            }
        }

        // Print final statistics
        print_stats(cache);
        
    } catch (const std::exception& e) {
        // Handle any errors during execution
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}