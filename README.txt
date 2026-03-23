Antony Goldenberg implemented most of the functionality for the cache functions and the modification for the FIFO eviction
Viguen Pogosyan provided the starting code with initializations and basic helper functions for LRU + wrote the README report

Below are the commands we used to generate the output for the report and the corresponding results:

# 1. Fully Associative, Write-allocate, Write-back, LRU
./csim 1 256 4096 write-allocate write-back lru < traces/gcc.trace > fully_assoc_gcc_wab_lru.txt

Total loads: 318197
Total stores: 197486
Load hits: 318014
Load misses: 183
Store hits: 197370
Store misses: 116
Total cycles: 33078700


# 2. Fully Associative, Write-allocate, Write-back, FIFO
./csim 1 256 4096 write-allocate write-back fifo < traces/gcc.trace > fully_assoc_gcc_wab_fifo.txt

Total loads: 318197
Total stores: 197486
Load hits: 317995
Load misses: 202
Store hits: 197368
Store misses: 118
Total cycles: 37072281

# 3. Fully Associative, No-write-allocate, Write-through, LRU
./csim 1 256 4096 no-write-allocate write-through lru < traces/gcc.trace > fully_assoc_gcc_nwa_lru.txt

Total loads: 318197
Total stores: 197486
Load hits: 317946
Load misses: 251
Store hits: 190030
Store misses: 7456
Total cycles: 45958976

# 4. Fully Associative, No-write-allocate, Write-through, FIFO
./csim 1 256 4096 no-write-allocate write-through fifo < traces/gcc.trace > fully_assoc_gcc_nwa_fifo.txt

Total loads: 318197
Total stores: 197486
Load hits: 317946
Load misses: 251
Store hits: 190030
Store misses: 7456
Total cycles: 45958976

# 5. Fully Associative, Write-allocate, Write-back, LRU
./csim 1 256 4096 write-allocate write-back lru < traces/swim.trace > fully_assoc_swim_wab_lru.txt

Total loads: 220668
Total stores: 82525
Load hits: 220607
Load misses: 61
Store hits: 82451
Store misses: 74
Total cycles: 14127132

# 6. Fully Associative, Write-allocate, Write-back, FIFO
./csim 1 256 4096 write-allocate write-back fifo < traces/swim.trace > fully_assoc_swim_wab_fifo.txt

Total loads: 220668
Total stores: 82525
Load hits: 220607
Load misses: 61
Store hits: 82451
Store misses: 74
Total cycles: 14127132

# 7. Fully Associative, No-write-allocate, Write-through, LRU
./csim 1 256 4096 no-write-allocate write-through lru < traces/swim.trace > fully_assoc_swim_nwa_lru.txt

Total loads: 220668
Total stores: 82525
Load hits: 220562
Load misses: 106
Store hits: 73491
Store misses: 9034
Total cycles: 19400953

# 8. Fully Associative, No-write-allocate, Write-through, FIFO
./csim 1 256 4096 no-write-allocate write-through fifo < traces/swim.trace > fully_assoc_swim_nwa_fifo.txt

Total loads: 220668
Total stores: 82525
Load hits: 220562
Load misses: 106
Store hits: 73491
Store misses: 9034
Total cycles: 19400953

# 9. Direct Mapped, Write-allocate, Write-back, LRU
./csim 256 1 4096 write-allocate write-back lru < traces/gcc.trace > direct_mapped_gcc_wab.txt

Total loads: 318197
Total stores: 197486
Load hits: 317611
Load misses: 586
Store hits: 197244
Store misses: 242
Total cycles: 116227097

# 10. Direct Mapped, No-write-allocate, Write-through, LRU
./csim 256 1 4096 no-write-allocate write-through lru < traces/gcc.trace > direct_mapped_gcc_nwa.txt

Total loads: 318197
Total stores: 197486
Load hits: 317653
Load misses: 544
Store hits: 189904
Store misses: 7582
Total cycles: 75961757

# 11. Direct Mapped, Write-allocate, Write-back, LRU
./csim 256 1 4096 write-allocate write-back lru < traces/swim.trace > direct_mapped_swim_wab.txt

Total loads: 220668
Total stores: 82525
Load hits: 219851
Load misses: 817
Store hits: 82421
Store misses: 104
Total cycles: 134036776

# 12. Direct Mapped, No-write-allocate, Write-through, LRU
./csim 256 1 4096 no-write-allocate write-through lru < traces/swim.trace > direct_mapped_swim_nwa.txt

Total loads: 220668
Total stores: 82525
Load hits: 219805
Load misses: 863
Store hits: 73428
Store misses: 9097
Total cycles: 96916933

# 13. Set-Associative, Write-allocate, Write-back, LRU
./csim 256 16 256 write-allocate write-back lru < traces/gcc.trace > set_assoc_gcc_wab_lru.txt

Total loads: 318197
Total stores: 197486
Load hits: 317721
Load misses: 476
Store hits: 196762
Store misses: 724
Total cycles: 8297607

# 14. Set-Associative, Write-allocate, Write-back, FIFO
./csim 256 16 256 write-allocate write-back fifo < traces/gcc.trace > set_assoc_gcc_wab_fifo.txt

Total loads: 318197
Total stores: 197486
Load hits: 317721
Load misses: 476
Store hits: 196761
Store misses: 725
Total cycles: 8310407

# 15. Set-Associative, No-write-allocate, Write-through, LRU
./csim 256 16 256 no-write-allocate write-through lru < traces/gcc.trace > set_assoc_gcc_nwa_lru.txt

Total loads: 318197
Total stores: 197486
Load hits: 317272
Load misses: 925
Store hits: 182064
Store misses: 15422
Total cycles: 26167936

# 16. Set-Associative, No-write-allocate, Write-through, FIFO
./csim 256 16 256 no-write-allocate write-through fifo < traces/gcc.trace > set_assoc_gcc_nwa_fifo.txt

Total loads: 318197
Total stores: 197486
Load hits: 317271
Load misses: 926
Store hits: 182064
Store misses: 15422
Total cycles: 26174335

# 17. Set-Associative, Write-allocate, Write-back, LRU
./csim 256 16 256 write-allocate write-back lru < traces/swim.trace > set_assoc_swim_wab_lru.txt

Total loads: 220668
Total stores: 82525
Load hits: 220472
Load misses: 196
Store hits: 81728
Store misses: 797
Total cycles: 6658197

# 18. Set-Associative, Write-allocate, Write-back, FIFO
./csim 256 16 256 write-allocate write-back fifo < traces/swim.trace > set_assoc_swim_wab_fifo.txt

Total loads: 220668
Total stores: 82525
Load hits: 220472
Load misses: 196
Store hits: 81728
Store misses: 797
Total cycles: 6658197

# 19. Set-Associative, No-write-allocate, Write-through, LRU
./csim 256 16 256 no-write-allocate write-through lru < traces/swim.trace > set_assoc_swim_nwa_lru.txt

Total loads: 220668
Total stores: 82525
Load hits: 220120
Load misses: 548
Store hits: 71647
Store misses: 10878
Total cycles: 12051467

# 20. Set-Associative, No-write-allocate, Write-through, FIFO
./csim 256 16 256 no-write-allocate write-through fifo < traces/swim.trace > set_assoc_swim_nwa_fifo.txt

Total loads: 220668
Total stores: 82525
Load hits: 220120
Load misses: 548
Store hits: 71647
Store misses: 10878
Total cycles: 12051467

The experiments confirm the expected trends:

Fully Associative Caches:
They achieve extremely high hit rates. However, the large block size (4096 bytes) results in heavy miss penalties. For example, while the write-allocate, write-back LRU configuration has very few misses (183 for gcc), the total cycles remain high (~33.08 million), and using FIFO or write-through further increases the cycle count.

Direct Mapped Caches:
These experience more misses than fully associative caches. Although using no-write-allocate with write-through helps reduce cycles (e.g., ~75.96 million for gcc) compared to write-allocate with write-back (~116.23 million for gcc), the overall performance still lags behind due to increased conflicts.

Set-Associative Caches:
With a smaller block size (256 bytes), they significantly reduce miss penalties. The write-allocate, write-back LRU configuration achieves the lowest cycle counts (~8.30 million for gcc and ~6.66 million for swim) while maintaining a high hit rate.

Based on these results, the set-associative configuration (256 sets, 16 blocks per set, 256 bytes per block, write-allocate, write-back, LRU) appears to be the best overall design for the tested traces, with an excellent balance between hit rate and cycle efficiency.