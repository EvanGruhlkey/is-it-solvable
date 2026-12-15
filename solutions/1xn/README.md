# Solving 1 × n chess

**White wins exactly when $n = 6$ or $n = 8$.** Every other legal starting position in this family is a draw. Black never has a forced win.

The boards below run from 1 × 4 to 1 × 9, left to right. White wins on the third and fifth boards.

![Starting boards for lengths 4 through 9](assets/small.svg)

White moves first. The only file is a. Rank 1 is at the bottom and rank n at the top. Position strings list the squares from a1 upward. A king steps one square, a knight jumps exactly two, and a rook slides along an unobstructed line. A move cannot capture a king or leave its own king in check. Stalemate and infinite play are draws. There is no move clock.

## Why start at 3?

![One square cannot hold both kings. Two squares force them together. Three squares allow a gap.](assets/minimum.svg)

| Length | Starting position | Reason                                                                                        |
| ------ | ----------------- | --------------------------------------------------------------------------------------------- |
| 0      | No board          | There are no squares.                                                                         |
| 1      | No legal setup    | Two kings need distinct squares.                                                              |
| 2      | No legal setup    | The kings would attack each other.                                                            |
| 3      | `K.k`             | White cannot enter the middle square. White is out of check, so the game starts in stalemate. |

Negative lengths are outside the model. **Lengths below 3 have no game value.** The starts for lengths 4 and 5 are `KRrk` and `KR.rk`, respectively. From length 6 onward the starting position is `KNR`, followed by $n-6$ empty squares, then `rnk`. Uppercase pieces are White.

## Theorem

Let $V(n)$ be the game value for White, with a win worth $1$, a draw $0$, and a loss $-1$. Let $D(n)$ count plies to mate under optimal play. A ply is one move by one player. We write $\infty$ when neither side can force mate.

$$
V(n)=\begin{cases}
1 & n\in\{6,8\},\\
0 & \text{otherwise},
\end{cases}
\qquad
D(n)=\begin{cases}
1 & n=6,\\
11 & n=8,\\
\infty & \text{otherwise}.
\end{cases}
\quad (n\ge 3)
$$

## Proof

### 1. White can always avoid losing

For every $n\ge 6$, White can take Black’s rook on square $n-2$ immediately.

![On 1 × 9, White captures the rook on 7. Black’s knight on 8 shields the king on 9.](assets/stalemate.svg)

Black’s knight occupies the king’s only neighboring square. Moving the knight would expose its king to the white rook. Black has no legal move and is out of check. That is **stalemate**. White can therefore guarantee at least a draw.

### 2. The exceptions occur on small boards

- **3** starts in stalemate.
- **4 and 5** let White trade rooks by capturing immediately. Black’s king recaptures. On 5, if White advances the rook just one square instead, Black takes it. A bare king cannot force mate.
- **6** lets the white knight capture Black’s rook on 4 and attack the king on 6. Black’s own knight blocks the only escape. A knight check cannot be blocked.

![On six squares, the knight jumps from 2 to 4 and delivers immediate mate.](assets/mate.svg)

- **7** gives Black a defense on square 4. If White opens with the knight or rook to 4, Black’s rook takes it. If White recaptures, Black’s knight jumps from 6 to 4 and takes the remaining attacker. If White declines to recapture, Black can take the remaining rook. White can still choose the immediate stalemate.
  **On eight squares, White mates in exactly 11 plies.** To see why, let $W_m$ be the set of positions, including the side to move, from which White can force checkmate within $m$ plies. Let $S(P)$ be the set of legal successors of position $P$.

Start with $W_0$, the positions in which Black is checkmated. For each $m\ge0$, retain every position in $W_m$ and add positions by these two rules.

- White to move — add $P$ if $S(P)\cap W_m\ne\varnothing$.
- Black to move — add $P$ if $S(P)\ne\varnothing$ and $S(P)\subseteq W_m$.

The first rule lets White choose one winning move. The second requires a win against every Black reply and excludes stalemate. By induction, the first index at which a position appears is its exact distance to mate.

Applying these rules after White jumps from 2 to 4 gives the following three replies.

| Black’s reply              | First index after the reply | Total plies including the opening pair |
| -------------------------- | --------------------------: | -------------------------------------: |
| Rook takes the knight on 4 |                           3 |                                      5 |
| Rook moves to 5            |                           5 |                                      7 |
| Knight jumps from 7 to 5   |                           9 |                                     11 |

Black chooses the longest line, so the knight opening takes $2+\max\{3,5,9\}=11$ plies against optimal defense. The other three openings move White’s rook to 4, 5 or 6. None of the resulting positions belongs to $W_{10}$. Thus no other opening can improve on 11.

<details>
<summary>Play through all 11 plies of one optimal game on 1 × 8</summary>

Read left to right across the first six boards, then continue on the next row. Each board after the first shows one more ply.

![All twelve positions from the eight-square start through White’s final rook capture on 5.](assets/line.svg)

A gold outline marks the destination. A red outline marks a king in check. The final rook controls every square between itself and the black king.

</details>

### 3. Black can avoid losing for every n ≥ 9

White’s king starts blocked. That leaves a rook move or a knight jump.

**If White moves the rook**, the immediate capture draws by step 1. If White stops short on square $t$, Black takes the rook. White’s only reply is to jump the knight to 4. When $t=4$, that trades both rooks and Black jumps the knight to $n-3$. When $t>4$, Black takes the knight too, leaving White with a bare king.

**If White moves the knight**, Black slides the rook to **square 5**.

![On nine squares, White jumps from 2 to 4 and Black slides the rook from 7 to 5.](assets/defense.svg)

Why does the argument start at 9? A knight on 6 attacks square 8. On the eight-square board, Black must answer that check. On every longer board the king is beyond reach. Red marks square 8 in both examples.

![The knight on 6 attacks the king on 8 but misses the king on 9.](assets/reach.svg)

Black can now keep the game within three positions unless White gives up the rook. The diagram shows positions A, B and C from left to right on length 9. On longer boards the black king stays on $n$ and its knight moves between $n-1$ and $n-3$.

![Three positions with White to move. A has White’s king on 1 and rook on 3. B moves the king to 2. C moves the rook to 2.](assets/cycle.svg)

| Position | White’s choice     | Black’s reply                                                   |
| -------- | ------------------ | --------------------------------------------------------------- |
| A        | King or rook to 2  | Knight to $n-3$, reaching B or C                                |
| B or C   | Undo the last move | Knight back to $n-1$, returning to A                            |
| A        | Knight to 2 or 6   | Take White’s rook. White has no legal move.                     |
| B or C   | Knight to 6        | Take White’s rook with check. Only a king recapture can answer. |

These are all legal choices. Repeating the cycle forever draws. Leaving it leads to a terminal position or the rookless ending below.

From B on nine squares, White takes the knight on 6. Black takes the rook on 3 with check, and White’s king recaptures.

![From B on nine squares, White takes the knight on 6, Black takes the rook on 3, and White’s king recaptures.](assets/exit.svg)

### 4. The rookless ending is safe for Black

While White has a knight, Black keeps its king on $n$ or $n-1$. Any surviving black knight stays at least three squares from $n$, at an odd distance from that endpoint. A two-square jump preserves this parity.

A white knight checking one of the last two squares cannot check the other. If it checks the king on $n$, it must occupy $n-2$, so the white king cannot occupy that square and guard $n-1$. If it checks the king on $n-1$, the white king is too far away to guard $n$. Black’s own knight is clear of both escape squares.

If Black has no legal move, the escape argument shows that the position is stalemate. Otherwise, take any legal move. Only two cases can break the invariant while White still has a knight.

1. **The king steps from $n-1$ to $n-2$ without capturing the knight.** White’s knight cannot be on $n-2$, so it does not attack $n$. Black can step to $n$ instead.
2. **The knight jumps from $n-3$ to $n-1$.** By parity this is the only jump that can cross the boundary. Black’s king must be on $n$. Jumping to $n-5$ instead leaves the king equally safe, since a knight’s attack cannot be blocked. If White’s king occupies $n-5$, Black can move its king to $n-1$. White’s knight cannot attack that square because Black’s knight occupies $n-3$.

White cannot alter the location of either black piece except by capturing the knight. The invariant can therefore be maintained indefinitely. If White loses its knight, a bare king cannot give legal check.

Thus Black can avoid mate for every $n\ge9$. White can also avoid mate by step 1. Together with the small cases, this proves the theorem. $\square$
