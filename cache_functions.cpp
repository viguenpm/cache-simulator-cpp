#include "cache_functions.h"
#include <cmath>
#include <iostream>

/*
 * Helper function to check if a number is a power of two
 * Used to validate cache configuration parameters
 */
bool is_power_of_two(uint32_t n) {
    // A power of two has exactly one bit set in binary representation
    return (n != 0) && ((n & (n - 1)) == 0);
}

/*
 * Initialize the cache structure with given parameters (basically a constructor)
 * Allocates memory for all sets and slots
 * Sets up FIFO queues if needed
 */
Cache initialize_cache(uint32_t num_sets, uint32_t blocks_per_set, uint32_t block_size,
                      bool write_allocate, bool write_back, const std::string& eviction_policy) {
    Cache cache;
    cache.num_sets = num_sets;
    cache.blocks_per_set = blocks_per_set;
    cache.block_size = block_size;
    cache.write_allocate = write_allocate;
    cache.write_back = write_back;
    cache.eviction_policy = eviction_policy;
    
    // Resize the sets vector to hold all cache sets
    cache.sets.resize(num_sets);
    
    // Initialize each set and its slots
    for (size_t i = 0; i < cache.sets.size(); i++) {
        // Resize slots vector to hold all blocks for this set
        cache.sets[i].slots.resize(blocks_per_set);
        
        // Initialize FIFO queue if using FIFO replacement
        if (eviction_policy == "fifo") {
            for (uint32_t j = 0; j < blocks_per_set; j++) {
                cache.sets[i].fifo_queue.push(j);
            }
        }
    }
    
    return cache;
}

/*
 * Calculate set index and tag from memory address
 * Uses cache configuration to split the address into components
 */
std::pair<uint32_t, uint32_t> calculate_set_and_tag(const Cache& cache, uint32_t address) {
    // Calculate number of bits needed for block offset
    uint32_t block_offset_bits = log2(cache.block_size);
    // Calculate number of bits needed for set index
    uint32_t set_index_bits = log2(cache.num_sets);
    
    // Extract set index from address
    uint32_t set_index = (address >> block_offset_bits) & (cache.num_sets - 1);
    // Extract tag from remaining address bits
    uint32_t tag = address >> (block_offset_bits + set_index_bits);
    
    return std::pair<uint32_t, uint32_t>(set_index, tag);
}

/*
 * Find a slot in a set that matches the given tag
 * Returns a pair indicating if found and the slot index
 */
std::pair<bool, uint32_t> find_slot(const Set& set, uint32_t tag) {
    // Check each slot in the set
    for (uint32_t i = 0; i < set.slots.size(); i++) {
        // Slot must be valid and tag must match
        if (set.slots[i].valid && set.slots[i].tag == tag) {
            return std::pair<bool, uint32_t>(true, i);
        }
    }
    return std::pair<bool, uint32_t>(false, 0);
}

/*
 * Find an available slot to replace based on eviction policy
 * For FIFO: Uses the queue to find oldest inserted block
 * For LRU: Finds block with oldest access time
 */
uint32_t find_available_slot(Cache& cache, Set& set, uint32_t tag) {
    // FIFO policy uses the queue to track insertion order
    if (cache.eviction_policy == "fifo" && !set.fifo_queue.empty()) {
        uint32_t available = set.fifo_queue.front();
        set.fifo_queue.pop();
        return available;
    }
    else {
        // For LRU or when FIFO queue is empty, find least recently used
        uint32_t available_index = 0;
        uint32_t min_ts;
        
        // Determine which timestamp to use based on policy
        if (cache.eviction_policy == "fifo") {
            min_ts = set.slots[0].load_ts;  // FIFO uses load time
        } else {
            min_ts = set.slots[0].access_ts; // LRU uses access time
        }
        
        // Search for the best available slot
        for (uint32_t i = 1; i < set.slots.size(); i++) {
            uint32_t current_ts;
            if (cache.eviction_policy == "fifo") {
                current_ts = set.slots[i].load_ts;
            } else {
                current_ts = set.slots[i].access_ts;
            }
            
            // Prefer invalid slots first (they're empty)
            if (!set.slots[i].valid) {
                return i;
            }
            // Track slot with oldest timestamp
            if (current_ts < min_ts) {
                min_ts = current_ts;
                available_index = i;
            }
        }
        return available_index;
    }
}

/*
 * Handle a cache miss by loading new block into cache
 * - Selects available slot using replacement policy
 * - Handles write-back if needed
 * - Loads new block and updates data
 */
void handle_cache_miss(Cache& cache, Set& set, uint32_t tag, bool is_store) {
    // Find which slot to replace
    uint32_t available_index = find_available_slot(cache, set, tag);
    Slot& available = set.slots[available_index];
    
    // If available is dirty and valid, write it back to memory
    if (available.valid && available.dirty) {
        // Each 4-byte chunk takes 100 cycles to write back
        cache.total_cycles += 100 * (cache.block_size / 4);
    }
    
    // Load new block into the available slot
    available.tag = tag;
    available.valid = true;
    available.load_ts = ++cache.current_time;
    available.access_ts = cache.current_time;

    // Mark dirty if this is a store and we're using write-back
    available.dirty = is_store && cache.write_back;
    
    // Update FIFO queue if using FIFO policy
    if (cache.eviction_policy == "fifo") {
        set.fifo_queue.push(available_index);
    }
}

/*
 * Process a load operation
 * - Looks up address in cache
 * - Updates stats
 * - Handles hits and misses 
 */
void process_load(Cache& cache, uint32_t address) {
    // Calculate which set and tag this address maps to
    std::pair<uint32_t, uint32_t> set_and_tag = calculate_set_and_tag(cache, address);
    uint32_t set_index = set_and_tag.first;
    uint32_t tag = set_and_tag.second;
    Set& set = cache.sets[set_index];
    
    // Update load stats
    cache.load_count++;
    std::pair<bool, uint32_t> found = find_slot(set, tag);
    bool hit = found.first;
    uint32_t slot_index = found.second;
    
    if (hit) {
        // Cache hit - update stats
        cache.load_hits++;
        cache.total_cycles += 1;  // Cache hit takes 1 cycle
        
        // Update access timestamp for LRU
        set.slots[slot_index].access_ts = ++cache.current_time;
    } else {
        // Cache miss - update stats
        cache.load_misses++;
        // Memory access takes 100 cycles per 4 bytes
        cache.total_cycles += 100 * (cache.block_size / 4);
        // Handle the miss by loading the block
        handle_cache_miss(cache, set, tag, false);
    }
}

/*
 * Process a store operation
 * - Similar to load but with write policy considerations
 * - Handles write-allocate and write-through/write-back policies
 */
void process_store(Cache& cache, uint32_t address) {
    // Calculate which set and tag this address maps to
    std::pair<uint32_t, uint32_t> set_and_tag = calculate_set_and_tag(cache, address);
    uint32_t set_index = set_and_tag.first;
    uint32_t tag = set_and_tag.second;
    Set& set = cache.sets[set_index];
    
    // Update store stats
    cache.store_count++;
    std::pair<bool, uint32_t> found = find_slot(set, tag);
    bool hit = found.first;
    uint32_t slot_index = found.second;
    
    if (hit) {
        // Cache hit - update stats
        cache.store_hits++;
        cache.total_cycles += 1;  // Cache hit takes 1 cycle
        
        // For write-through, always write to memory (100 cycles)
        if (!cache.write_back) {
            cache.total_cycles += 100;
        }
        // For write-back, just mark dirty
        else {
            set.slots[slot_index].dirty = true;
        }
        
        // Update access time for LRU
        set.slots[slot_index].access_ts = ++cache.current_time;
    } else {
        // Cache miss - update stats
        cache.store_misses++;
        
        if (cache.write_allocate) {
            // Write-allocate: load the block first (400 cycles for 16 bytes)
            cache.total_cycles += 100 * (cache.block_size / 4);
            handle_cache_miss(cache, set, tag, true);
            
            // Then perform the store to cache (1 cycle)
            cache.total_cycles += 1;
            
            // For write-through, write to memory (100 cycles)
            if (!cache.write_back) {
                cache.total_cycles += 100;
            }
        } else {
            // No-write-allocate: write directly to memory (100 cycles)
            cache.total_cycles += 100;
        }
    }
}

/*
 * Print cache stats in required format
 */
void print_stats(const Cache& cache) {
    std::cout << "Total loads: " << cache.load_count << std::endl;
    std::cout << "Total stores: " << cache.store_count << std::endl;
    std::cout << "Load hits: " << cache.load_hits << std::endl;
    std::cout << "Load misses: " << cache.load_misses << std::endl;
    std::cout << "Store hits: " << cache.store_hits << std::endl;
    std::cout << "Store misses: " << cache.store_misses << std::endl;
    std::cout << "Total cycles: " << cache.total_cycles << std::endl;
}

/*
 * Validate all command line parameters
 * Returns true if all parameters are valid
 */
bool validate_parameters(uint32_t num_sets, uint32_t blocks_per_set,
                       uint32_t block_size, const std::string& write_allocate,
                       const std::string& write_back, const std::string& eviction_policy) {
    // Validate numeric parameters are powers of two
    if (!is_power_of_two(num_sets)) {
        std::cerr << "Error: Number of sets must be a power of 2" << std::endl;
        return false;
    }
    
    if (!is_power_of_two(blocks_per_set)) {
        std::cerr << "Error: Number of blocks per set must be a power of 2" << std::endl;
        return false;
    }
    
    if (!is_power_of_two(block_size) || block_size < 4) {
        std::cerr << "Error: Block size must be a power of 2 and at least 4 bytes" << std::endl;
        return false;
    }
    
    // Validate policy strings exactly match required values
    if (write_allocate != "write-allocate" && write_allocate != "no-write-allocate") {
        std::cerr << "Error: write-allocate policy must be either 'write-allocate' or 'no-write-allocate'" << std::endl;
        return false;
    }
    
    if (write_back != "write-through" && write_back != "write-back") {
        std::cerr << "Error: write policy must be either 'write-through' or 'write-back'" << std::endl;
        return false;
    }
    
    if (eviction_policy != "lru" && eviction_policy != "fifo") {
        std::cerr << "Error: eviction policy must be either 'lru' or 'fifo'" << std::endl;
        return false;
    }
    
    // Validate policy combinations
    if (write_allocate == "no-write-allocate" && write_back == "write-back") {
        std::cerr << "Error: Cannot have no-write-allocate with write-back policy" << std::endl;
        return false;
    }
    
    return true;
}