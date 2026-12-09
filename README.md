# Minimax Chess
<img width="500" height="350" alt="736016381-2e1677ee-9630-4fc3-bc44-ce310fd19a0f (1)" src="https://github.com/user-attachments/assets/dc7c542b-bc69-4d46-aa39-8fd697681963" />

## Installation
### Clone repo
```bash
git clone https://github.com/pauel74/chess.git
cd chess/
```
### Compile and run
```bash
# compile with optimizations
g++ -O2 chess.cpp -o chess && ./chess
```
>i suggest increasing the font size a little bit (e.g. with kitty)
`- g++ -O2 chess.cpp -o chess && kitty -o font_size=25 ./chess`
### Evaluation

- **Material:** piece value × 5 (pawn 5, knight/bishop 15, rook 25, queen 45, king 5000)
- **Pawns:** +1 per square advanced (-1 on start square, up to +4 before promotion)
- **Developed knights/bishops:** +3 once off the back rank
- **Center (d4, e4, d5, e5):** +4 (3 + 1)
- **Near center (c–f on ranks 4–5):** +1
- **King:** gets no center bonus
