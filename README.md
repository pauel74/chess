# Minimax Chess
<img width="500" height="350" alt="736016381-2e1677ee-9630-4fc3-bc44-ce310fd19a0f (1)" src="https://github.com/user-attachments/assets/dc7c542b-bc69-4d46-aa39-8fd697681963" />

### Features
- Colored chess board in the terminal (ANSI colors, Unicode pieces)
- Full move validation for all pieces, including blocked paths
- Castling
- Pawn promotion to queen
- Check, checkmate and stalemate detection (king turns red when in check)
- Short input (`e4`) or full input (`e2e4`), with a piece choice when several pieces can move there
- Minimax AI with adjustable depth (`depth` command)
- Evaluation: material, center control, piece development and pawn advancement
- Random choice between equally good moves
- Live score display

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