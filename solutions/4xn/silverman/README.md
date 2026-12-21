# 4 × 5 chess · Silverman’s Chess

**Perfect play gives a draw.** White can open with **1.d3**. Black can answer **1...a3**, and after **2.b3** only **2...c3** holds. Every other Black move in that position lets White force mate.

## Starting position

White starts with two rooks, a queen and a king on the first rank and four pawns on the second. Black has the same arrangement on the fifth and fourth ranks. White moves first.

![Silverman’s starting position. Both back ranks read rook, queen, king, rook from left to right.](assets/start.svg)

Pawns can advance two squares on their first move if both squares are empty. En passant is legal on the immediate reply. Pawns promote to a queen, rook, bishop or knight. Castling is unavailable. Checkmate wins. Stalemate and infinite play draw.

A ply is one move by one player. Read the diagrams from left to right. Gold marks the destination and red marks a king in check.

## Exact solution

Let $S$ be the starting position. Write $V(s)$ for the result from White’s perspective, with a win worth $+1$, a draw $0$ and a loss $-1$. Write $v(m)$ for the value after White opens with $m$. White chooses the largest value and Black chooses the smallest.

White has four legal moves. The king, queen and rooks are blocked. Each pawn can move one square, but the black pawns occupy all four double-step destinations.

$$
V(S)=\max\{v(\mathrm{a3}),v(\mathrm{b3}),v(\mathrm{c3}),v(\mathrm{d3})\}.
$$

Black has a defense against each opening, so every entry is at most zero. White has a defense against every reply to **1.d3**, so $v(\mathrm{d3})\geq 0$. Combining the two bounds gives

$$
0\leq v(\mathrm{d3})\leq V(S)\leq 0
\quad\Longrightarrow\quad
\boxed{V(S)=v(\mathrm{d3})=0}.
$$

This proves that **1.d3 is optimal**. It leaves open whether another first move also draws.

## Proof

### Why Black can hold

Black needs one safe reply per opening. Each reply in the second column starts a verified strategy covering every legal White continuation.

| White opens | Black can play | Bound for White |
| --- | --- | --- |
| 1.a3 | 1...d3 | $v(\mathrm{a3})\leq 0$ |
| 1.b3 | 1...d3 | $v(\mathrm{b3})\leq 0$ |
| 1.c3 | 1...d3 | $v(\mathrm{c3})\leq 0$ |
| 1.d3 | 1...a3 | $v(\mathrm{d3})\leq 0$ |

Consider the two captures after White opens on an edge file. Black can answer **1.a3 d3 2.axb4+** with **2...Qxb4**. Against **1.d3 a3 2.dxc4**, Black instead plays **2...axb2+**. The check buys time to recover the pawn after **3.Qxb2 Qxc4**.

### Why White can hold

After **1.d3**, Black’s d-pawn is blocked. The a-, b- and c-pawns can advance, and the c-pawn can also capture on d3. These are all four replies.

| Black’s reply | White can play |
| --- | --- |
| 1...a3 | 2.b3 |
| 1...b3 | 2.a3 |
| 1...c3 | 2.b3 |
| 1...cxd3 | 2.cxd3 |

Let $u(r)$ be the value after **1.d3** and Black’s reply $r$. Each White continuation in the table guarantees at least a draw, so each $u(r)\geq 0$. Black chooses the reply, giving

$$
v(\mathrm{d3})=\min\{u(\mathrm{a3}),u(\mathrm{b3}),u(\mathrm{c3}),u(\mathrm{cxd3})\}\geq 0.
$$

The move tables show the first choices. The proof that these choices keep working is the closure check below.

### Why 2...c3 is the only drawing move

![White plays d3, Black advances a3, White plays b3 and Black closes the c-file with c3.](assets/opening.svg)

Let $T$ be the position after **1.d3 a3 2.b3**, just before the last diagram. Black has five moves. Write $D_W(s)$ for the fewest further plies in which White can force mate, or $\infty$ if White cannot force mate.

| Black’s move | White’s continuation | $D_W$ after Black’s move | Result for White |
| --- | --- | ---: | --- |
| **2...c3** | 3.Rd2 | $\infty$ | Draw |
| 2...cxb3 | 3.cxb3 | 11 | Win |
| 2...cxd3 | 3.cxd3 | 11 | Win |
| 2...Qa4 | 3.bxa4 | 15 | Win |
| 2...Ra4 | 3.bxc4 | 17 | Win |

**The two pawn captures lead to the same position.** On the left, Black takes the b-pawn. In the middle, Black takes the d-pawn. In either case White’s c-pawn recaptures. White now has pawns on a2, b3 and d3, Black’s c-pawn is gone and Black is to move.

![After either black pawn capture, White recaptures into the position on the right.](assets/captures.svg)

Call the position on the right $U$. From $U$, White can force mate in ten plies, but cannot do so in eight. It is Black’s turn, so the mate must come on an even ply. Counting White’s recapture gives the same distance in both lines.

$$
1+D_W(U)=1+10=\boxed{11}.
$$

The mate search also rules out a faster White move in either position.

After **2...c3**, White’s strategy still covers the position and Black’s strategy chooses this move. Together they give value zero. Since Black minimizes White’s result, the five rows give

$$
V(T)=\min\{0,1,1,1,1\}=\boxed{0}.
$$

Only the first entry attains that minimum. **2...Ra4** delays mate the longest among the losing moves, but **2...c3** avoids mate entirely.

### How the draw is verified

A position records the pieces, whose turn it is and any en passant square. Let $L(s)$ be its set of legal successors. For each player $A$, let $W_A$ contain the positions in that player’s strategy and $E_A$ the endgames where the tables give $A$ a win or draw. Set $H_A=W_A\cup E_A$.

The verifier starts at $S$. At every nonterminal position $s\in W_A$ it checks

$$
\begin{cases}
L(s)\cap H_A\ne\varnothing & \text{if } A \text{ moves},\\
L(s)\subseteq H_A & \text{if the opponent moves}.
\end{cases}
$$

In the first case the verifier checks the specific move recorded in the strategy. In the second it generates every legal reply. No terminal position may be checkmate against $A$.

By induction, every finite prefix of play following the strategy stays covered until the game ends or reaches a safe endgame. If play continues forever, the result is a draw. This is why a repeated position is allowed in a non-loss proof.

| Strategy | Positions outside the tables | Moves checked | Distinct endgame positions reached |
| --- | ---: | ---: | ---: |
| White | 99,701 | 136,794 | 16,095 |
| Black | 12,520,322 | 21,237,824 | 2,664,819 |

Both strategies pass from the starting position. White can avoid losing and Black can avoid losing. Therefore **Silverman’s Chess is a draw under perfect play**. ∎

## One game under perfect play

Following the two strategies gives this line.

**1.** d3 a3 **2.** b3 c3 **3.** Rd2 Ra4 **4.** bxa4 cxd2+ **5.** Kxd2 Qxa4 **6.** Qb3 Qxb3 **7.** cxb3 Kb5 **8.** Rc1 Rc5 **9.** Rxc5+ Kxc5 **10.** Kc2 Kb5 **11.** Kb1 Ka5 **12.** Kc2 Kb5

![White and Black move their kings back and forth on moves 11 and 12.](assets/repeat.svg)

After **12...Kb5**, the board and side to move are exactly as they were after **10...Kb5**. The players can repeat those four plies indefinitely. The strategy checks also cover every deviation from the line.

## A draw can still contain a losing move

**1.c3 bxc3 2.Qd3? Qxb2#**. The queen takes the pawn on b2. White’s king cannot take the queen because the pawn on c3 protects it.

![White advances c3, Black captures from b4, White plays Qd3 and Black mates on b2.](assets/mate.svg)

After **1.b3 cxb3 2.c4?**, Black needs exactly three plies. **2...Qxc4+** leaves only **3.Qc2 Qxc2#** and **3.Kb2 a3#**. Black has no mate in one from the position after 2.c4.

<details>
<summary>How the exact mate distances are calculated</summary>

Let $M_h(s)$ equal 1 if White can force mate within $h$ plies and 0 otherwise. At a terminal position it equals 1 exactly when Black is checkmated. At every nonterminal position $M_0(s)=0$ and

$$
M_{h+1}(s)=
\begin{cases}
\displaystyle\max_{t\in L(s)} M_h(t) & \text{White to move},\\
\displaystyle\min_{t\in L(s)} M_h(t) & \text{Black to move}.
\end{cases}
$$

White needs one winning move. Black must have no escape. Induction on $h$ proves the recurrence, and $D_W$ is the first horizon for which $M_h=1$.

After Black’s second move, White can mate only on odd plies. The exact searches for the four winning branches therefore reduce to these adjacent possible mate times.

| Position after | Last failed horizon | First successful horizon |
| --- | ---: | ---: |
| 2...cxb3 | 9 | 11 |
| 2...cxd3 | 9 | 11 |
| 2...Qa4 | 13 | 15 |
| 2...Ra4 | 15 | 17 |

For example, after **2...Qa4**, $M_{13}=0$ and $M_{15}=1$. Black can survive through White’s seventh turn from that position, but White can force mate on the eighth. For **2...c3**, the two strategy proofs give a draw for all horizons.

</details>

<details>
<summary>Endgame construction and additional checks</summary>

The endgame tables process smaller material counts first, then fewer pawns within a fixed count. Mark a checkmated position as a loss for the player to move. Mark a position as a win when a move reaches a loss. Mark a nonterminal position as a loss when every move reaches a win. Continue until neither rule adds a position.

Each remaining nonterminal position has a move to another unresolved position and no move to a loss for the opponent. Both players can therefore avoid defeat, and stalemates are draws. Positions with a pending en passant option are evaluated from their legal replies.

| Coverage | Symmetry-reduced positions | Successors checked |
| --- | ---: | ---: |
| All 146 classes with two to five pieces | 56,560,329 | 341,413,455 |
| 24 selected six-piece classes | 151,195,692 | 965,822,201 |
| Total | 207,756,021 | 1,307,235,656 |

The counts include positions outside the starting game. Two strategy replay programs share these tables. One generates moves independently of the search engine. The table consistency check uses the builder’s move rules.


</details>

