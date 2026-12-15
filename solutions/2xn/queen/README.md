# 2 × n chess · King and queen

**The starting position is a draw under perfect play for every finite integer n ≥ 3.**

## Starting position

The board has two files and n ranks. White starts at the bottom with the king on a1 and the queen on b1. Black starts at the top with the king on aₙ and the queen on bₙ. White moves first.

![King and queen starting position on a board with two files and six ranks](assets/start.svg)

Standard piece moves apply without castling. Checkmate wins. Stalemate and infinite play draw. Read the diagrams from left to right. Gold marks a move’s destination and red marks a king in check.

## Legal lengths

On a two-file board the kings are always within one file of each other. Their ranks must therefore differ by at least two, ruling out n = 1 and n = 2. The first legal length is n = 3.

## Proof

A bare king cannot legally give check. Capturing the opposing queen therefore guarantees at least a draw.

White can guarantee safety by capturing Black’s queen up the b-file. Black can recapture with the king. If White leaves the queen on the b-file, Black can take it along that file. White’s king cannot block this capture on the first move because its own queen occupies b1 and Black’s queen attacks b2.

The only remaining opening is a diagonal move to a2, giving check. At n = 3, Black’s queen can take White’s queen diagonally. For n ≥ 4, Black moves the queen diagonally to the a-file on rank n − 1.

![White gives check, Black blocks, White takes the blocking queen and Black recaptures](assets/pin.svg)

The two queens now stand between the kings. White’s queen cannot leave the a-file while the king stays behind it, since that would expose the king to check. If White moves the king or slides the queen short of a capture, Black takes the white queen. If White takes Black’s queen, Black’s king recaptures safely because the kings remain n − 2 ≥ 2 ranks apart.

Black has a defense against every opening. White also has a safe opening, so the result is a draw. ∎

## A draw can still contain a losing move

On 2 × 4, White can lose immediately by moving the king from a1 to a2. Black moves the queen from b4 to a3. The black king protects the queen, which covers every escape square. White’s queen cannot capture the attacker or block an adjacent check.

![White advances the king and Black delivers checkmate in one move](assets/mistake.svg)
