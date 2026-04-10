# Algorithms

## Shuffle Mechanism
**Implementation:** Fisher-Yates Algorithm.

To inject randomness across the deck dynamically, the Fisher-Yates formulation operates on an array sequence moving inversely. Starting from the highest inclusive undealt card index descending, it swaps exactly one arbitrary card from an earlier bounds with the iterator's position.

- **Time Complexity:** $O(N)$ strictly, where $N$ pertains inherently only to the undealt available length of the target array, avoiding looping over drawn indices.
- **Space Complexity:** $O(1)$. Utilizing a solitary intermediary `Card` variable handles the pointer swap locally, thereby preserving structural integrity. 

## Encapsulation Encoding/Decoding Bit-Shifting
**Implementation:** Constant Time Big-Endian Bitwise Insertion.

By identifying that mathematical overlap behaves in a deterministic periodicity corresponding heavily modulo 4 logic patterns per card cycle ($4 \times 6 = 24 / 8 = 3$), we deploy discrete bitwise alignments traversing $i \pmod 4$:
- Step `0`: Inserts exclusively the top 6 bits shifted firmly by `<< 2` against the current byte.
- Step `1`: Sifts standard boundaries assigning top portions with `>> 4` cascading to `<< 4` into proceeding indices.
- Step `2`: Assumes the secondary bit fragment cascading components forward identically using `>> 2` cascading to `<< 6`.
- Step `3`: Rounds out the mathematical period capturing all remaining 6-bits organically terminating at byte closure.

- **Time Complexity:** $O(N)$ mapped sequentially scaling across $N$ elements statically resolving in highly predictable sequential iterations.
- **Space Complexity:** $O(1)$ dynamic requirement (relying only on caller constraints). Given arrays must fit rigidly static block capacities (39 bytes buffer bounds for exactly 52 parameters), the auxiliary allocation inside compression cycles encompasses identically just integer trackers resulting in an absolutely flat ceiling.
