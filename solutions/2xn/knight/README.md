# 2 × n chess · King and knight

**The starting position is a draw under perfect play for every finite integer n ≥ 4.**

## Starting position

The board has two files and n ranks. White starts at the bottom with the king on a1 and the knight on b1. Black starts at the top with the king on aₙ and the knight on bₙ. White moves first.

![King and knight starting position on a board with two files and six ranks](assets/start.svg)

Standard piece moves apply without castling. Checkmate wins. Stalemate and infinite play draw. Read the diagrams from left to right. Gold marks a move’s destination and red marks a king in check.

## Legal lengths

On a two-file board the kings are always within one file of each other. Their ranks must therefore differ by at least two, ruling out n = 1 and n = 2.

At n = 3 each knight attacks the opposing king, so both kings start in check. The first legal length is n = 4.

![Illegal three-rank start beside a legal four-rank start](assets/knight-start.svg)

## Proof

A knight on this board must change files and travel exactly two ranks. Whenever a king is in check, it can usually escape by changing files on its own rank. The checking knight cannot attack its own file, and the opposing king remains at least two ranks away.

![The checked white king changes files on the first rank](assets/escape.svg)

What if the king’s own knight occupies the escape square? The enemy king cannot be on the checking knight’s rank. The only free square there is attacked by the defending knight, which would leave the player who just moved in check.

The checked king can therefore step one rank toward the attacking knight on the same file. That square is empty, the knight cannot attack it from one rank away, and the opposing king is still at least two ranks away. **Every check has an escape.** Neither side can deliver checkmate, so the game is a draw. ∎
