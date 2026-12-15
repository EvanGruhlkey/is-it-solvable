# 2 × n chess · King and rook

**The starting position is a draw under perfect play for every finite integer n ≥ 3.**

## Starting position

The board has two files and n ranks. White starts at the bottom with the king on a1 and the rook on b1. Black starts at the top with the king on aₙ and the rook on bₙ. White moves first.

![King and rook starting position on a board with two files and six ranks](assets/start.svg)

Standard piece moves apply without castling. Checkmate wins. Stalemate and infinite play draw. Read the diagrams from left to right. Gold marks a move’s destination and red marks a king in check.

## Legal lengths

On a two-file board the kings are always within one file of each other. Their ranks must therefore differ by at least two, ruling out n = 1 and n = 2. The first legal length is n = 3.

## Proof

A bare king cannot legally give check. Capturing the opposing rook therefore guarantees at least a draw.

White can take the black rook up the b-file. Black can safely recapture with the king because the two kings are still at opposite ends.

![White takes the rook and Black recaptures](assets/exchange.svg)

For Black’s defense, consider every other opening. White’s king cannot enter the b-file because its own rook occupies b1 and Black’s rook attacks b2. The white rook cannot move to a1 because its king is there. So the white rook remains on the open b-file, where Black can take it. Both sides can avoid losing. ∎
