# Minimax Chess
<img width="500" height="350" alt="image" src="https://github.com/user-attachments/assets/2e1677ee-9630-4fc3-bc44-ce310fd19a0f" />

## Installation
### Clone repo
```bash
git clone https://github.com/pauel74/chess.git
cd chess/
```
### Compile and run
```bash
g++ chess.cpp -o chess && ./chess
```
>i suggest increasing the font size a little bit (e.g. with kitty)
`g++ chess.cpp -o chess && kitty -o font_size=25 ./chess`
### Difficulty

difficulty is set by the search depth in `bestMove`:
>swap out the `1` for your value

```cpp
int score = minimax(board, 1, false);
```

Value|Strength
-|-|
|0| grabs any piece
|1| sees your answer to its move
|2| a bit harder but noticeably slower
>everything beyond is yet extremely slow
