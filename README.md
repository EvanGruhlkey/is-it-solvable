## Is chess solvable?

As of now, only on smaller boards.

But how far can we go?

## Solutions

Can we determine the outcome of a game without exploring every reachable position?

| Board                          | Variants Proven |
| ------------------------------ | --------------- |
| [1×n](solutions/1xn/README.md) | 2/2             |
| [2×n](solutions/2xn/README.md) | 4/4             |
| 3×n                            | 0               |
| [4×n](solutions/4xn/README.md) | 1/2             |
| ⋮                              | ⋮               |
| 8×n                            | 0               |

### 1×n Variants

| Variant                                            | Original Board | Outcome                                         | Status |
| -------------------------------------------------- | -------------- | ----------------------------------------------- | ------ |
| [Gardner's Chess](solutions/1xn/gardner/README.md)         | 1×8            | 	White wins in 11 plies | Proven |
| [Doc Pop's Chess](solutions/1xn/docpop/README.md) | 1×16           | 	White wins in 41 plies                                        | Proven   |

### 2×n Variants

Each player starts with a king and one additional piece.

| Variant                                         | Valid Lengths | Outcome | Status |
| ----------------------------------------------- | ------------- | ------- | ------ |
| [King + Rook](solutions/2xn/rook/README.md)     | $n \geq 3$    | Draw    | Proven |
| [King + Knight](solutions/2xn/knight/README.md) | $n \geq 4$    | Draw    | Proven |
| [King + Bishop](solutions/2xn/bishop/README.md) | $n \geq 3$    | Draw    | Proven |
| [King + Queen](solutions/2xn/queen/README.md)   | $n \geq 3$    | Draw    | Proven |

### 4×n Variants

| Variant | Original Board | Outcome | Status |
| --- | --- | --- | --- |
| [Glimne’s Microchess](solutions/4xn/microchess/README.md) | 4×5 | Draw | Proven |
| [Silverman’s Chess](solutions/4xn/silverman/README.md) | 4×5 | Draw | Proven |

Individual variants are solved for their specified starting positions.

Generalized solutions hold for all valid board lengths.

## Some Results

Individual boards solved through exhaustive state-space exploration
and retrograde analysis. 1xn uses Gardner's variant and 2xn uses King + Rook

| Board | Reachable Positions | Outcome | Mate (Plies) |
| ----- | ------------------: | ------- | -----------: |
| 1×3   |                   1 | Draw    |            — |
| 1×4   |                   3 | Draw    |            — |
| 1×5   |                   9 | Draw    |            — |
| 1×6   |                   3 | White   |            1 |
| 1×7   |                 219 | Draw    |            — |
| 1×8   |               1,241 | White   |           11 |
| 1×9   |               2,814 | Draw    |            — |
| 2×3   |                   8 | Draw    |            — |
| 3×3   |              36,360 | White   |            1 |
| 3×4   |             589,128 | Draw    |            — |

Board dimensions are expressed as files × ranks

## Controls

- **Space:** Pause / resume
- **Up / Down:** Adjust speed
- **Left / Right:** Change board
- **N:** Step
- **R:** Restart
- **A:** Toggle automatic progression

## Credits

Chess piece artwork by Colin M. L. Burnett (GPLv2+), distributed
through Lichess.
