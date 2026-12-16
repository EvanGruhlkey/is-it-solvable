# 1 × 8 chess · Gardner’s Chess

**White can force checkmate in exactly 11 plies.** The only winning first move is to jump the knight from 2 to 4.

## Starting position

The board has one file and eight ranks. White starts at the bottom with the king on a1, the knight on a2 and the rook on a3. Black starts with the king on a8, the knight on a7 and the rook on a6. White moves first.

![Gardner’s starting position with two empty squares between the rooks](assets/start.svg)

The king moves one square, the knight jumps exactly two squares and the rook slides any distance along the file until blocked. A move cannot leave your king in check. Checkmate wins. Stalemate and infinite play draw.

Read the diagrams from left to right. Gold marks a move’s destination and red marks a king in check. A ply is one move by one player. Since there is only one file, N4 means the knight jumps to a4. K and R stand for king and rook. The symbols ×, + and # mean capture, check and checkmate.

## Exact solution

Let $G_8$ be the starting position. Write $D(s)$ for the fewest plies in which White can force mate from a position $s$, with $D(s)=\infty$ if White cannot force mate. White minimizes this distance and Black maximizes it.

After **N4**, Black’s replies **R×4**, **R5** and **N5** leave 3, 5 and 9 plies respectively. Counting the opening pair gives

$$
D(G_8)=2+\max\{3,5,9\}=\boxed{11}.
$$

Equivalently, let $M_d(s)$ be 1 if White can force mate from $s$ within $d$ plies and 0 otherwise. For every nonnegative integer $d$, the closed form for this starting position is

$$
M_d(G_8)=
\begin{cases}
0 & d<11,\\
1 & d\geq 11.
\end{cases}
$$

White mates on the sixth turn.

## Proof

White’s king is blocked. The rook can move to 4, 5 or 6. The knight can jump to 4.

### Moving the rook

**R×6 draws immediately.** Black’s knight blocks the king’s only escape square. Moving the knight would expose the king to White’s rook. Black has no legal move and is out of check, so the game ends in stalemate.

![White takes the black rook on 6 and pins the knight on 7, stalemating Black](assets/stalemate.svg)

**R5 loses.** Black plays R×5. White must play N4 and Black replies R×4#.

**R4 also loses.** Black plays N5. If the rook retreats to 3, Black plays N×3#. If White takes the knight on 5, Black recaptures with the rook and the same N4, R×4# finish follows.

### Jumping the knight to 4

**N4 wins.** Black has three replies.

- **R×4.** White recaptures with R×4. Black must play N5 and White plays R×5#.
- **R5.** White plays K2. If Black takes the knight, White wins with the same R×4, N5, R×5# sequence. If the rook retreats to 6, White plays N×6#.
- **N5.** White plays N×6+ and Black must play K7.

The first reply leads to mate in just five plies.

![White plays N4, recaptures on 4 and takes the last black knight on 5 with mate](assets/quick.svg)

These first two distances are exact. After **R×4**, White cannot give check immediately. After **R5**, White has four choices. Black answers K2 or R2 with R×4, N2 with R×3 and N6+ with R×6. The N2 line ends in stalemate. In each other line White has no check on the next turn. This rules out mate in three more plies against R5.

The last reply gives Black the longest defense. After N4, N5, N×6+ and K7, White has the move on the fourth board below.

![The knights jump to 4 and 5. White takes the rook on 6 with check and Black moves the king to 7](assets/defense.svg)

**White plays R4.** Black can either take the white knight or give check.

If Black plays **K×6**, White plays K2. Moving the black knight would now expose the king on 6 to the rook on 4. Black must play K7 and White plays R×5#.

![After R4 and K×6, White plays K2. The knight is pinned, so the king retreats to 7 and White mates on 5](assets/pin.svg)

If Black plays **N3+**, White plays K2. The black king cannot take the knight on 6 because the rook protects it, and the knight covers 8. Black’s knight must move.

- After **N1**, White plays N8#. The knight clears the rook’s line to the king.
- After **N5**, White plays N8. Black must take the knight with K×8 and White plays R×5#.

![White plays R4. Black checks on 3, White steps to 2 and Black returns the knight to 5](assets/block.svg)

This gives White a forced mate in at most 11 plies.

### Why Black can last 11 plies

White can give mate only on odd plies. It therefore suffices to show that Black can prevent mate by ply nine, White’s fifth turn.

Black answers **N4 with N5**. If White plays N2, Black plays N×3#. Against each of White’s other moves Black plays K7.

Consider N×6+ first. After K7 we reach the same position as in the winning line. White has the king on 1, rook on 3 and knight on 6. Black has the knight on 5 and king on 7. White has three turns left to mate by ply nine.

![White to move on ply five with the rook on 3 and knight on 6 against the knight on 5 and king on 7](assets/fifth.svg)

| White’s move on ply five | Black’s defense |
| --- | --- |
| R×5 | Stalemate. The rook protects 6 and the knight covers 8. |
| R2 | N3+ forces R×3, again stalemate. |
| R4 | N3+ leaves R×3, which stalemates, or K2. After K2, Black plays N5. White has one turn left and cannot give check. |
| K2, N4 or N8 | Black takes the rook with N×3. |

In the last row, if White’s king takes the knight on 3, Black takes White’s knight on 6. Otherwise Black can play N1. White’s knight stays on even squares and cannot check a king on 7. A bare king cannot legally give check.

White could also have played K2 or R2 **before** taking the rook on 6. After Black’s K7, White must either take the rook or undo that move. Taking the rook gives exactly the K2 or R2 position in the table. Undoing the move allows N×3+, forcing K2, and Black plays R×4 to remove White’s last attacker.

So N5 prevents mate by ply nine, and White’s winning line forces mate by ply eleven. That makes the distance after N4, N5 exactly nine plies.

For the four openings in order **R4, R5, R×6, N4**, the remaining distances are $\infty,\infty,\infty,10$. The first three are infinite because a loss or a draw gives White no forced mate. Including White’s first move, the full minimax calculation is

$$
\begin{aligned}
D(G_8)&=1+\min\{\infty,\infty,\infty,10\}\\
      &=1+1+\max\{3,5,9\}\\
      &=11.
\end{aligned}
$$

Thus White plays **N4** and Black’s longest defense is **N5**. ∎

<details>
<summary>Play through all 11 plies of one optimal game</summary>

**1.** N4 N5 **2.** N×6+ K7 **3.** R4 N3+ **4.** K2 N5 **5.** N8 K×8 **6.** R×5#

Read across the first six boards, then continue on the second row.

![All twelve positions from the start through White’s last rook capture on 5](assets/line.svg)

White offers the knight on 8. In this line Black’s king takes it and White captures the remaining black knight on 5. The rook attacks the king and covers its only escape square, 7.

</details>
