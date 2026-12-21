# 4 × 5 chess · Glimne’s Microchess

**The starting position is a draw under perfect play.** White can hold with **1.Nb3+**. Black has exactly one legal reply, **1...Kb4**. The result holds with or without castling.

## Starting position

White starts with a rook on a1, bishop on b1, knight on c1, king on d1 and pawn on d2. Black has the same pieces rotated 180 degrees. White moves first.

![White has RBNK along rank 1 and a pawn on d2. Black has KNBR along rank 5 and a pawn on a4.](assets/start.svg)

Standard chess moves apply. Pawns advance one square and capture diagonally. They can promote to a queen, rook, bishop or knight. There is no double step or en passant. Checkmate wins. Stalemate and infinite play draw.

With castling enabled, White castles by moving the king from d1 to b1 and the rook from a1 to c1. Black moves the king from a5 to c5 and the rook from d5 to b5. The usual restrictions on previous moves, intervening pieces and attacked squares apply. The second ruleset disables castling for both players.

Read each diagram from left to right. Gold marks the destination and red marks check.

## How White holds

**1.Nb3+** checks the king on a5. Black’s own pawn occupies a4 and knight occupies b5. A knight check cannot be blocked and Black cannot take the knight. That leaves **1...Kb4**. White continues with **2.Nxc5**, taking the bishop.

![White jumps from c1 to b3 with check, Black moves to b4 and White takes the bishop on c5.](assets/knight.svg)

This opening works under both rulesets. After Kb4, Black has lost castling rights. White can follow the verified strategy for the game without castling and simply leave White’s own right unused. An extra castling option cannot remove a stalemate here. Whenever castling is legal, the rook can also slide one square toward the king without exposing it.

With castling enabled, **1.Ba2** also draws. The bishop now attacks the rook on d5 along a2–b3–c4–d5. A drawing continuation is **1...Rd4 2.Bb3**.

![White develops the bishop to a2, Black moves the rook to d4 and White plays Bb3.](assets/bishop.svg)

## How Black holds

White has eleven legal first moves. Each column gives one verified reply that guarantees Black at least a draw. Black can win against some openings.

| White | With castling | Without castling |
| --- | --- | --- |
| Kc2 | Na3+ | Na3+ |
| Ra2 | Nc3+ | Nc3+ |
| Ra3 | Nxa3 | Nxa3 |
| Rxa4+ | Kxa4 | Kxa4 |
| Ba2 | Rd4 | Rd4 |
| Bc2 | Nc3# | Nc3# |
| Bd3 | Na3 | Na3 |
| Na2 | Bd4 | Bd4 |
| Nb3+ | Kb4 | Kb4 |
| Nd3 | Bd4 | Bd4 |
| d3 | a3 | Na3 |

## Proof of the draw

Give a White win value +1, a draw 0 and a Black win −1. Let V be the value at the start with optimal play. A White strategy that avoids losing gives a lower bound. A Black strategy that avoids losing gives an upper bound.

$$
0 \leq V \leq 0 \quad\Longrightarrow\quad V=0.
$$

To establish both inequalities, the computer checks a strategy for each side under each ruleset. At every position where the defending side moves, its strategy must specify one legal move. At every opponent turn, the strategy must cover **every legal reply**. A repeated node must represent exactly the same board, turn and castling rights.

| Ruleset | White strategy nodes | Black strategy nodes |
| --- | ---: | ---: |
| Castling allowed | 42,334 | 241,676 |
| Castling disabled | 5,393 | 199,399 |

The verifier follows every edge from the starting position. A finite line must finish in a safe terminal position or a verified endgame where the defending side can avoid losing. A line that stays in the graph forever is a draw.

For the endgames the verifier constructs its own tables. It marks checkmates as losses for the player to move. A position is a win if some move reaches a loss. A nonterminal position is a loss if every move reaches a win. Stalemates stay drawn. When no more positions can be marked, each remaining nonterminal position has a move that stays in the remaining set and no move to a loss for the opponent. Both sides can therefore avoid losing there.

These tables omit castling. The verifier accepts a table entry only when the opponent of the side being defended has lost castling rights. The defending side can then ignore any right it retains.

All four strategies passed. The check covered **488,802 nodes, 795,297 edges and 190,873 endgame probes**. The rebuilt tables cover **181,575,712 legal positions** across 206 material classes, counting the colors separately. Both bounds hold for each ruleset, so **perfect play draws**. ∎

## Two losing openings

**1.Bc2? Nc3#** ends the game immediately. White’s knight, bishop and pawn occupy c1, c2 and d2. The pawn appears to be able to take the checking knight, but moving it would expose the king on d1 to the rook on d5.

![White blocks the king’s last escape square on c2. Black’s knight jumps from b5 to c3 with mate.](assets/trap.svg)

**1.Rxa4+? Kxa4** gives up the rook. Black’s reply is forced. Both sides have now lost castling rights, so the resulting position is identical in the two games.

![White captures the pawn on a4 with check and Black takes the rook with the king.](assets/rook.svg)

A separate search found that after Rxa4+, Black can force mate in **exactly 33 further plies**, including Kxa4. That is mate on Black’s seventeenth move. The search tests every odd depth from 1 through 33. Black needs one winning continuation on each Black turn and must cover every legal defense on each White turn. Depth 31 fails and depth 33 succeeds. Black can only mate on odd plies counted from this position.

## Two examples of perfect play

Each line pairs a verified White strategy with a verified Black strategy. The lines stop at drawn five-piece endgames.

**With castling**  
**1.** Ba2 Rd4 2. Bb3 Ba3 3. Kc2 axb3+ 4. Nxb3+ Kb4 5. Nxd4 Nxd4+ 6. Kd3 Kb3 7. Rxa3+

**Without castling**  
**1.** Nb3+ Kb4 2. Nxc5 Rxc5 3. Ba2 Na3 4. Rc1 Rxc1+ 5. Kxc1 Kc5 6. Kb2 Nc4+ 7. Bxc4


