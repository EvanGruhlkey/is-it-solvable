# 2 × n chess · King and bishop

**The starting position is a draw under perfect play for every finite integer n ≥ 3.**

## Starting position

The board has two files and n ranks. White starts at the bottom with the king on a1 and the bishop on b1. Black starts at the top with the king on aₙ and the bishop on bₙ. White moves first.

![King and bishop starting position on a board with two files and six ranks](assets/start.svg)

Standard piece moves apply without castling. Checkmate wins. Stalemate and infinite play draw. Read the diagrams from left to right. Gold marks a move’s destination and red marks a king in check.

## Legal lengths

On a two-file board the kings are always within one file of each other. Their ranks must therefore differ by at least two, ruling out n = 1 and n = 2. The first legal length is n = 3.

## Proof

On two files a bishop moves exactly one diagonal step. Each player can use the same defense.

1. Move the bishop diagonally inward from b1 to a2 for White or from bₙ to the a-file on rank n − 1 for Black.
2. Keep the king on its home rank. Whenever checked, switch files on that rank.
3. When safe, shuttle the bishop between a2 and b3 for White. Black uses the same pattern from the top, moving between file a on rank n − 1 and file b on rank n − 2.

![Each bishop moves inward, then White continues to the third rank](assets/bishops.svg)

White cannot give check on the first move. A king cannot legally give check, and the only bishop move lands on the same file as Black’s king. Black can therefore begin the defense too. If the bishops meet on the same square, the second bishop captures the first.

The shuttle is safe. The enemy king cannot occupy the bishop’s next square because it would already be in check. Moving the bishop cannot uncover a longer diagonal attack. During a check, the attacking bishop is on the neighboring rank, so the other square on the home rank is free and safe.

If the defending bishop is captured, the bare king can always switch files when checked. When safe it can make any legal move, or draw by stalemate. Thus either player can avoid mate indefinitely. ∎
