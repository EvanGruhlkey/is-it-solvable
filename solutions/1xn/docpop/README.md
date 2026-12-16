# 1 × 16 chess · Doc Pop’s Chess

**White can force checkmate in exactly 41 plies.** White advances the pawn from 6 to 7. Black’s longest defense is to advance the pawn from 11 to 10.

## Starting position

The board has one file and sixteen ranks. White starts at the bottom with the king, queen, rook, bishop, knight and pawn on a1 through a6. Black starts with the same pieces on a16 through a11. White moves first.

![Doc Pop’s starting position with four empty squares between the pawns](assets/start.svg)

The king moves one square. The knight jumps two or three squares. The rook slides along the file until blocked. The bishop slides along every other square, ignoring pieces on the opposite color. The queen moves like a rook or a bishop. A pawn moves or captures one square forward. On its first move it can advance two squares if both are empty. There is no promotion.

A move cannot leave your king in check. Checkmate wins. Stalemate and infinite play draw. There is no move clock.

Read the diagrams from left to right. Gold marks a move’s destination and red marks a king in check. A ply is one move by one player. Since there is only one file, P7 means the pawn advances to a7. K, Q, R, B and N stand for king, queen, rook, bishop and knight. The symbols ×, + and # mean capture, check and checkmate.

## Exact solution

Let $P_{16}$ be the starting position. Write $D(s)$ for the fewest plies in which White can force mate from a position $s$, with $D(s)=\infty$ if White cannot force mate.

After **P7**, Black’s replies **N9**, **P9**, **N10** and **P10** leave 3, 7, 9 and 39 plies respectively. Including the first two plies gives

$$
D(P_{16})=2+\max\{3,7,9,39\}=\boxed{41}.
$$

White mates on the twenty-first turn. There are two things to prove. White must have a way to win by ply 41 against every reply, and Black must have a way to survive through ply 39 against every opening. Only White’s turns, the odd plies, can end in a White win.

## Proof

White plays **P7**. On the even squares, White’s queen on 2 and bishop on 4 now face Black’s knight on 12, rook on 14 and king on 16. Only the knight stands between the bishop and the rook.

Black has four legal moves. The knight can jump to 9 or 10, and the pawn can advance to 9 or 10.

### The knight jumps to 9

White plays **B×14+**. The bishop attacks the king on 16 over the queen on 15. There is no even square between 14 and 16 to block the check. The king cannot move to 15 because its own queen is there. Black must play Q×14.

White’s queen follows the bishop up the even squares and plays **Q×14#**. The queen attacks 16 like a bishop and covers 15 like a rook.

![White clears 6, Black clears 12 and White sacrifices the bishop on 14 before mating with the queen](assets/trap.svg)

This is mate in five plies. The same three moves, **B×14+, Q×14, Q×14#**, finish the next two cases as soon as White clears the even squares.

### The pawn advances to 9

White plays **B×12**, taking the knight. Black has two moves.

- **B11** leaves the even squares clear. White mates on 14.
- **P8** blocks the queen’s path. White removes the pawn with Q×8. Black must move the bishop, which stays on odd squares. White mates on 14.

![Black advances two squares. White takes the knight on 12, Black pushes to 8 and White takes the pawn with the queen](assets/double.svg)

White mates within nine plies.

### The knight jumps to 10

White plays **B6**. Black’s knight blocks its own pawn, so the knight has to move again.

- **N×7** clears the even squares. White mates on 14.
- **N8** or **N12** lets White take the knight with the bishop. Black must now move the pawn.

![Black jumps to 10. White moves the bishop to 6, Black jumps to 8 and White takes the knight](assets/jump10.svg)

If the pawn advances to 9, White mates on 14. If it advances to 10, White takes it with whichever piece is immediately behind it on the even squares. That is the bishop if it stands on 8 and the queen if the bishop stands on 12. Black must move the bishop along the odd squares, leaving White free to mate on 14. This takes at most eleven plies from the start.

### The pawn advances to 10

White plays **B×10**. Black now has five legal replies.

- **N9** allows the same three-move finish on 14.
- **N×10** takes the bishop. White recaptures with Q×10.
- **B11, B9 or B×7** leaves the knight on 12. White takes it with B×12.

The first diagram shows the exchange on 10.

![Both pawns advance. White’s bishop, Black’s knight and White’s queen take turns capturing on 10](assets/advance.svg)

The second shows why moving the bishop to 11 leaves the knight exposed. White’s bishop can pass over 11 on its way to 12.

![After the pawn advances to 10, White takes it, Black plays B11 and White takes the knight on 12](assets/bishop.svg)

This leaves four positions after five plies, all with Black to move. Read each position from a1 to a16. Uppercase letters are White’s pieces, lowercase letters are Black’s and a dot is an empty square.

| Black’s second move | White’s third move | Position | Plies to mate |
| --- | --- | --- | ---: |
| N×10 | Q×10 | `K.R.N.P..Q..brqk` | 36 |
| B11 | B×12 | `KQR.N.P...bB.rqk` | 32 |
| B9 | B×12 | `KQR.N.P.b..B.rqk` | 30 |
| B×7 | B×12 | `KQR.N.b....B.rqk` | 12 |

If Black plays N9 on the fourth ply, White mates on ply seven. In the other four lines, adding the five plies already played to the largest entry in the table gives

$$
5+\max\{36,32,30,12\}=41.
$$

This proves the upper bound for P7. To prove that 41 is exact, we also have to allow White to choose other moves at every turn, including the first.

### Calculating the mate distances

Let $L(s)$ be the set of legal successor positions, including whose turn it is. Define $M_d(s)$ to be 1 if White can force mate within $d$ plies and 0 otherwise.

If Black is checkmated, $M_d(s)=1$ for every $d$. At any other terminal position it is 0. For a position with legal moves, $M_0(s)=0$ and

$$
M_{d+1}(s)=
\begin{cases}
\displaystyle\max_{t\in L(s)}M_d(t) & \text{White to move},\\
\displaystyle\min_{t\in L(s)}M_d(t) & \text{Black to move}.
\end{cases}
$$

A maximum of zeros and ones is 1 when at least one move wins. A minimum is 1 only when every reply loses for Black. The terminal rules handle stalemate before either operation applies. Each step reduces the number of plies left, so a repetition cannot supply a win by itself.

By induction on the remaining plies, the first successful depth is the exact distance to mate.

$$
D(s)=\min\{d\geq 0:M_d(s)=1\},
\qquad \min\varnothing=\infty.
$$

For example, in the first position of the table, $M_{34}=0$ and $M_{36}=1$. Black is to move, so White can mate only after an even number of further plies. The distance is therefore exactly 36.

### Why no opening wins sooner

White can open with P7, P8, N7 or N8. Black can answer **P10** against all four. Let $T(a,b)$ be the remaining mate distance after White’s opening $a$ and Black’s reply $b$. Applying the same calculation to these positions gives the following values in plies.

| White’s opening | N9 | P9 | N10 | **P10** |
| --- | ---: | ---: | ---: | ---: |
| **P7** | 3 | 7 | 9 | **39** |
| P8 | — | — | — | >39 |
| N7 | — | — | — | >39 |
| N8 | — | — | — | >39 |

The dashes mark entries the proof does not need. An entry of **>39** means White cannot force mate within 39 more plies. It leaves the eventual outcome of that line open.

**White can choose P7.** The largest entry in that row is 39, so White can force mate within 39 more plies against any reply.

$$
\max_b T(\mathrm{P7},b)=39.
$$

**Black can always play P10.** In that column White needs at least 39 more plies to force mate. Only P7 meets that deadline.

$$
\min_a T(a,\mathrm{P10})=39.
$$

The two bounds meet at P7, P10. White minimizes the time to mate and Black maximizes it, so

$$
\begin{aligned}
D(P_{16})&=2+\min_a\max_b T(a,b)\\
         &=2+39=41.
\end{aligned}
$$

The recurrence therefore has the following closed form at the starting position for every nonnegative integer $d$.

$$
M_d(P_{16})=
\begin{cases}
0 & d<41,\\
1 & d\geq 41.
\end{cases}
$$

Thus **P7 is the only opening that forces mate by ply 41**. ∎

## How the pawn delivers mate

In one optimal game, White’s pawn takes Black’s last rook on 12. The pawn checks from 13 and drives the king back to 15. The pawn advances to 14 with check and the king retreats to 16. White plays 15 for mate. The rook on 5 protects the pawn all the way up the file.

![White’s pawn drives the black king to 16 and gives mate on 15 with the rook behind it](assets/finish.svg)

<details>
<summary>Play through all 41 plies of one optimal game</summary>

**1.** P7 P10 **2.** B×10 N×10 **3.** Q×10 B11 **4.** Q6 Q13 **5.** P8 Q12 **6.** N7 B13 **7.** K2 B15

**8.** P9 Q×6+ **9.** R×6 R12 **10.** P10 R14 **11.** N5 R12 **12.** N8 B9 **13.** N11 B5 **14.** R×5 R15

**15.** N13+ R×13 **16.** P11 R12 **17.** P×12 K15 **18.** K1 K14 **19.** P13+ K15 **20.** P14+ K16 **21.** P15#

Read each row from left to right. The first board is the starting position. Every board after it shows one more move.

![The start and plies 1 through 5](assets/line1.svg)

![Plies 6 through 11](assets/line2.svg)

![Plies 12 through 17](assets/line3.svg)

![Plies 18 through 23](assets/line4.svg)

![Plies 24 through 29](assets/line5.svg)

![Plies 30 through 35](assets/line6.svg)

![Plies 36 through 41](assets/line7.svg)

</details>

