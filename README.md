# Huffman File Compression and Decompression

## Project Overview

A C++17-based lossless file compression system implementing Huffman Coding using greedy algorithms, binary trees and bit-level operations.

## Features

- Character frequency analysis
- Huffman tree construction
- Variable-length binary encoding
- Bit-level data compression
- Binary file decompression
- Original file reconstruction
- Archive validation and error handling

## Technologies Used

- C++17
- Standard Template Library (STL)
- Greedy Algorithms
- Binary Trees
- Priority Queues
- Bit Manipulation
- File Handling

## Data Structures

| Data Structure | Application |
|---|---|
| Priority Queue | Selecting minimum-frequency nodes |
| Binary Tree | Huffman tree construction |
| Array | Character frequency storage |
| Vector | Node and binary data storage |

## Working Principle

1. Read the input file and calculate byte frequencies.
2. Construct a Huffman tree using a min-heap.
3. Generate variable-length binary codes.
4. Pack encoded bits into a binary archive.
5. Reconstruct the Huffman tree during decompression.
6. Recover the original file.

## Compilation

```bash
g++ -std=c++17 -O2 huff.cpp -o huff
```

## Compression

```bash
./huff c tiny.txt compressed.hf
```

## Decompression

```bash
./huff d compressed.hf restored.txt
```

## Verification

```bash
cmp tiny.txt restored.txt
```

A successful comparison verifies byte-for-byte recovery.

## Limitations

The fixed frequency-table header can increase the size of small files. Compression efficiency depends on the distribution of bytes in the input.

## Experimental Results

| Performance Metric | Result |
|---|---|
| Original File Size | 65,536 bytes |
| Compressed File Size | 12,292 bytes |
| File Size Reduction | 81.24% |
| Compression Ratio | 5.33:1 |
| Byte-for-Byte Recovery | Passed |
| Automated Testing | Passed |

Results were verified using GitHub Actions on a generated repetitive-text dataset. Compression efficiency varies with input characteristics.

## Future Improvements

- Compact archive metadata
- Streaming compression for large files
- Compression performance optimization
- Graphical user interface
