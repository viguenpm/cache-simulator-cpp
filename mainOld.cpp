#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <cmath>
#include <sstream>

// Structure to represent a cache block.
struct CacheBlock {
    bool valid;
    unsigned int tag;
    bool dirty;          // Relevant only for write-back.
    unsigned long lastUsed; // For LRU tracking.
};

// Helper function to check if a number is a power of 2.
bool isPowerOfTwo(int n) {
    return (n > 0) && ((n & (n - 1)) == 0);
}

// Helper function to compute log base 2 of a power-of-2 integer.
int log2Int(int n) {
    int log = 0;
    while (n > 1) {
        n >>= 1;
        ++log;
    }
    return log;
}

int main(int argc, char* argv[]) {
    // Expected arguments:
    // argv[1]: number of sets (power-of-2)
    // argv[2]: number of blocks per set (power-of-2)
    // argv[3]: number of bytes per block (power-of-2, at least 4)
    // argv[4]: write-allocate or no-write-allocate
    // argv[5]: write-through or write-back
    // argv[6]: eviction policy (should be "lru" for milestone 2)
    if (argc != 7) {
        std::cerr << "Usage: " << argv[0] << " <numSets> <blocksPerSet> <blockSize> "
                  << "<write-allocate|no-write-allocate> <write-through|write-back> <lru>\n";
        return EXIT_FAILURE;
    }

    // Parse cache parameters.
    int numSets = std::stoi(argv[1]);
    int blocksPerSet = std::stoi(argv[2]);
    int blockSize = std::stoi(argv[3]);
    std::string writeAllocStr = argv[4];
    std::string writePolicyStr = argv[5];
    std::string evictionStr = argv[6];

    // Check parameters.
    if (!isPowerOfTwo(numSets)) {
        std::cerr << "Error: Number of sets must be a power of 2.\n";
        return EXIT_FAILURE;
    }
    if (!isPowerOfTwo(blocksPerSet)) {
        std::cerr << "Error: Blocks per set must be a power of 2.\n";
        return EXIT_FAILURE;
    }
    if (!isPowerOfTwo(blockSize) || blockSize < 4) {
        std::cerr << "Error: Block size must be a power of 2 and at least 4 bytes.\n";
        return EXIT_FAILURE;
    }

    bool writeAllocate;
    if (writeAllocStr == "write-allocate") {
        writeAllocate = true;
    } else if (writeAllocStr == "no-write-allocate") {
        writeAllocate = false;
    } else {
        std::cerr << "Error: Invalid write-allocate parameter. Use 'write-allocate' or 'no-write-allocate'.\n";
        return EXIT_FAILURE;
    }

    bool writeThrough = false;
    bool writeBack = false;
    if (writePolicyStr == "write-through") {
        writeThrough = true;
    } else if (writePolicyStr == "write-back") {
        writeBack = true;
    } else {
        std::cerr << "Error: Invalid write policy. Use 'write-through' or 'write-back'.\n";
        return EXIT_FAILURE;
    }
    if (!writeAllocate && writeBack) {
        std::cerr << "Error: no-write-allocate cannot be combined with write-back.\n";
        return EXIT_FAILURE;
    }

    // For Milestone 2, only LRU eviction is supported.
    if (evictionStr != "lru") {
        std::cerr << "Error: Only 'lru' eviction policy is supported for Milestone 2.\n";
        return EXIT_FAILURE;
    }

    // Initialize the cache.
    std::vector< std::vector<CacheBlock> > cache(numSets, std::vector<CacheBlock>(blocksPerSet));
    for (int i = 0; i < numSets; ++i) {
        for (int j = 0; j < blocksPerSet; ++j) {
            cache[i][j].valid = false;
            cache[i][j].dirty = false;
            cache[i][j].lastUsed = 0;
        }
    }

    // Calculate bit widths and memory transfer cost.
    int blockOffsetBits = log2Int(blockSize);
    int indexBits = log2Int(numSets);
    int memTransferCost = (blockSize / 4) * 100; // cost per block transfer.

    // Statistics counters.
    unsigned long totalLoads = 0, totalStores = 0;
    unsigned long loadHits = 0, loadMisses = 0;
    unsigned long storeHits = 0, storeMisses = 0;
    unsigned long totalCycles = 0;
    unsigned long timestamp = 0;  // For LRU ordering.

    // TODO: Process memory access trace from standard input.
    

    // Output the summary in the exact required format.
    std::cout << "Total loads: " << totalLoads << "\n";
    std::cout << "Total stores: " << totalStores << "\n";
    std::cout << "Load hits: " << loadHits << "\n";
    std::cout << "Load misses: " << loadMisses << "\n";
    std::cout << "Store hits: " << storeHits << "\n";
    std::cout << "Store misses: " << storeMisses << "\n";
    std::cout << "Total cycles: " << totalCycles << "\n";

    return EXIT_SUCCESS;
}
