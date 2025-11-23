#include "Connect4.h"
#include "Engine.h"


Connect4::Connect4()
    : board(rows, std::vector<Cell>(cols, EMPTY)),
      currentPlayer(RED)
{
}

bool Connect4::play(int col)
{
    // Validate column
    if (col < 0 || col >= cols)
        return false;
    
    // Find the lowest empty row in this column
    for (int row = rows - 1; row >= 0; row--)
    {
        if (board[row][col] == EMPTY)
        {
            board[row][col] = currentPlayer;
            
            // Switch players
            currentPlayer = (currentPlayer == RED) ? YELLOW : RED;
            return true;
        }
    }
    
    // Column is full
    return false;
}

Connect4::Cell Connect4::checkWinner() const
{
    // Check horizontal, vertical, and diagonal wins
    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            Cell cell = board[row][col];
            if (cell != EMPTY && checkWinAt(row, col, cell))
            {
                return cell;
            }
        }
    }
    
    return EMPTY;
}

bool Connect4::isFull() const
{
    for (int col = 0; col < cols; col++)
    {
        if (board[0][col] == EMPTY)
            return false;
    }
    return true;
}

Connect4::Cell Connect4::getCurrentPlayer() const
{
    return currentPlayer;
}

Connect4::Cell Connect4::getCell(int row, int col) const
{
    if (row < 0 || row >= rows || col < 0 || col >= cols)
        return EMPTY;
    return board[row][col];
}

void Connect4::reset()
{
    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            board[row][col] = EMPTY;
        }
    }
    currentPlayer = RED;
}

bool Connect4::checkWinAt(int row, int col, Cell player) const
{
    // Check horizontal (right)
    if (col + 3 < cols)
    {
        if (board[row][col] == player &&
            board[row][col + 1] == player &&
            board[row][col + 2] == player &&
            board[row][col + 3] == player)
        {
            return true;
        }
    }
    
    // Check vertical (down)
    if (row + 3 < rows)
    {
        if (board[row][col] == player &&
            board[row + 1][col] == player &&
            board[row + 2][col] == player &&
            board[row + 3][col] == player)
        {
            return true;
        }
    }
    
    // Check diagonal (down-right)
    if (row + 3 < rows && col + 3 < cols)
    {
        if (board[row][col] == player &&
            board[row + 1][col + 1] == player &&
            board[row + 2][col + 2] == player &&
            board[row + 3][col + 3] == player)
        {
            return true;
        }
    }
    
    // Check diagonal (down-left)
    if (row + 3 < rows && col - 3 >= 0)
    {
        if (board[row][col] == player &&
            board[row + 1][col - 1] == player &&
            board[row + 2][col - 2] == player &&
            board[row + 3][col - 3] == player)
        {
            return true;
        }
    }
    
    return false;
}

void Connect4::draw(Engine& engine, int col)
{
    SDL_Renderer* renderer = engine.getRenderer();

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            filledCircleColor(renderer, j * 100+50, i * 100+50, 35, static_cast<Uint32>(getCell(i, j)));
        }
    }

    // Draw preview token (semi-transparent) at the row it would land, if game is ongoing
    const Cell winner = checkWinner();
    const bool ongoing = (winner == EMPTY) && !isFull();
    if (ongoing && col >= 0 && col < cols)
    {
        int previewRow = -1;
        for (int r = rows - 1; r >= 0; --r)
        {
            if (board[r][col] == EMPTY)
            {
                previewRow = r;
                break;
            }
        }

        if (previewRow != -1)
        {
            SDL_Color color = {255, 0, 0, 255};
            if (getCurrentPlayer() == YELLOW) { color = {255, 255, 0, 255}; }
            engine.drawDisc(col * 100 + 50, previewRow * 100 + 50, 35, color, 128);
        }
    }

    // Draw separating line at y=600
    {
        int w = 0, h = 0;
        engine.getOutputSize(w, h);
        engine.drawLine(0, 600, w, 600, {0, 0, 0, 255});
    }

    // Draw status text
    {
        std::string status;
        if (winner == RED) status = "Red wins! Press R to reset.";
        else if (winner == YELLOW) status = "Yellow wins! Press R to reset.";
        else if (!ongoing) status = "Tie game! Press R to reset.";
        else status = (getCurrentPlayer() == RED) ? "Red's turn" : "Yellow's turn";

        engine.drawText(status, 350, 650, {255, 255, 255, 255});
    }
}


