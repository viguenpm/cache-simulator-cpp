#ifndef CACHE_FUNCTIONS_H
#define CACHE_FUNCTIONS_H

#include <cstdint>
#include <vector>
#include <string>
#include <queue>

/*
 * Cache Slot Structure
 * Represents a single cache block/line
 * - tag: The portion of memory address that identifies this block
 * - valid: Indicates if this slot contains valid data
 * - dirty: Indicates if this block has been modified (for write-back)
 * - load_ts: Timestamp when block was loaded (used for FIFO replacement)
 * - access_ts: Timestamp of last access (used for LRU replacement)
 */
struct Slot {
    uint32_t tag = 0;
    bool valid = false;
    bool dirty = false;
    uint32_t load_ts = 0;   // For FIFO eviction policy
    uint32_t access_ts = 0;  // For LRU eviction policy
};

/*
 * Cache Set Structure
 * Represents a set in the cache (collection of slots)
 * - slots: The actual cache blocks in this set
 * - fifo_queue: Queue to track insertion order for FIFO replacement
 */
struct Set {
    std::vector<Slot> slots;
    std::queue<uint32_t> fifo_queue; // Maintains FIFO order for eviction
};

/*
 * Cache Structure
 * Main cache structure containing all metadata and statistics
 * - sets: Collection of all cache sets
 * - Configuration parameters (size, policies)
 * - Statistics counters
 */
struct Cache {
    std::vector<Set> sets;         // All sets in the cache
    uint32_t num_sets;             // Number of sets (must be power of 2)
    uint32_t blocks_per_set;       // blocks per set
    uint32_t block_size;           // Size of each block in bytes (≥4, power of 2)
    bool write_allocate;           // Whether to allocate on write miss
    bool write_back;               // True for write-back, false for write-through
    std::string eviction_policy;   // "lru" or "fifo"
    uint32_t current_time = 0;     // Global timestamp for replacement policies

    // Performance stats
    uint64_t load_count = 0;    // Total load operations
    uint64_t store_count = 0;   // Total store operations
    uint64_t load_hits = 0;     // Loads that hit in cache
    uint64_t load_misses = 0;   // Loads that missed cache
    uint64_t store_hits = 0;    // Stores that hit in cache
    uint64_t store_misses = 0;  // Stores that missed cache
    uint64_t total_cycles = 0;  // Total simulated cycles
};

// Function declarations
bool is_power_of_two(uint32_t n);

Cache initialize_cache(uint32_t num_sets, uint32_t blocks_per_set, uint32_t block_size,
                      bool write_allocate, bool write_back, const std::string& eviction_policy);

std::pair<uint32_t, uint32_t> calculate_set_and_tag(const Cache& cache, uint32_t address);

std::pair<bool, uint32_t> find_slot(const Set& set, uint32_t tag);

uint32_t find_available_slot(Cache& cache, Set& set, uint32_t tag);

void handle_cache_miss(Cache& cache, Set& set, uint32_t tag, bool is_store);

void process_load(Cache& cache, uint32_t address);

void process_store(Cache& cache, uint32_t address);

void print_stats(const Cache& cache);

bool validate_parameters(uint32_t num_sets, uint32_t blocks_per_set,
                       uint32_t block_size, const std::string& write_allocate,
                       const std::string& write_back, const std::string& eviction_policy);

#endif // CACHE_FUNCTIONS_H