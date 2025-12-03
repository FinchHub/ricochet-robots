# Project 02 – Object-Oriented Turn-Based Grid Game

## Submission Instructions (GitHub Classroom + Codespaces)

1. Accept the assignment → creates your repo: `https://github.com/Seward-Classes/project-02-username`
2. Open in Codespaces and work there
3. Commit + Sync often to save your progress
4. Submit your repository link in Blackboard

---

## AI Usage Disclosure Requirement

**You must include a comment at the top of `main.cpp` disclosing your AI usage level.**

⚠️ **This disclosure is required even if you used no AI.**

---

## File Structure

All files at the **root** of your repository:
* `main.cpp` (include AI disclosure comment at top)
* `game.h` (replace "game" with your specific game name if desired)
* `game.cpp` (replace "game" with your specific game name if desired)

⚠️ **Temporary workaround:** Include `.cpp` files in `main.cpp` until we learn CMake.

---

## Stage 1 – Game Class Foundation

**Files:** `game.h`, `game.cpp`

Create a `Game` class that encapsulates all game logic with:

* **Private members:** 
  * Board representation (e.g., `std::vector<std::vector<int>>`)
  * Current player tracking
  * Game state variables
* **Constructor:** `Game()` → initializes board and sets starting player
* **Core methods:**
  * `void play(int move)` → executes a move for current player (parameters may vary)
  * `Status status() const` → returns current game state
  * `void display() const` → prints the board

**Important:** The Game class should have **no direct input/output operations** except for the `display()` method or a friend `operator<<`.

---

## Stage 2 – Enumerations and Game State

**Files:** Update `game.h` / `game.cpp`

### **Game Status Enumeration**
Use plain enums (not enum class) to represent game states:

```cpp
enum Status {
    ONGOING,
    PLAYER_1_WINS,
    PLAYER_2_WINS,
    DRAW
};
```

### **Board Elements Enumeration** (if applicable)
```cpp
enum BoardElement {
    EMPTY,
    PLAYER_1_PIECE,
    PLAYER_2_PIECE
};
```

### **Status Method Implementation**
The `status()` method should:
* Check for win conditions
* Check for draw conditions  
* Return appropriate enum value
* Handle ongoing game state

---

## Stage 3 – Game Logic Implementation

**Files:** Update `game.h` / `game.cpp`

### **Move Execution**
The `play(int move)` method (parameters may vary) should:
* Validate the move (if invalid, ignore without changing game state)
* Place the piece/do the turn for the current player
* Switch to the other player
* Handle game progression

### **Win Detection**
Implement win condition checking

### **Display Method**
The `display()` method or (operator<<) should:
* Print the current board state
* Show current player (optional)
* Format the board clearly

---

## Stage 4 – Main Function and User Interface

**Files:** `main.cpp`

### **Main Function Structure**
Keep `main()` small and focused on high-level game flow:

```cpp
int main() {
    Game game;
    
    while (game.status() == ONGOING) {
        game.display();
        
        // Get user input
        int move;
        std::cout << "Enter your move: ";
        std::cin >> move;
        
        game.play(move);
    }
    
    // Display final result
    game.display();
    // Show winner/draw message
    
    return 0;
}
```

### **Input Handling**
* Get user input separately from game logic
* Pass input to `game.play()` method
* Handle invalid input gracefully
* Provide clear prompts to user

### **Game Completion**
* Display final board state
* Show winner or draw message
* Handle game end gracefully

---

## Guidelines & Best Practices

✅ Use plain enums (not enum class) for game states and board elements  
✅ Keep Game class focused on logic, not input/output  
✅ Implement friend `operator<<` for clean board printing  
✅ Validate moves but ignore invalid ones without crashing  
✅ Use meaningful variable and function names  
✅ Add comments explaining complex game logic  
✅ Test with various game scenarios (wins, draws, invalid moves)  

---


## Submission Checklist

- [ ] **AI usage disclosure** at top of `main.cpp`
- [ ] All files at repository root
- [ ] Game class with proper encapsulation
- [ ] Plain enums for game states and board elements
- [ ] `play(int move)` method with move validation
- [ ] `status()` method returning appropriate enum
- [ ] `display()` method or friend `operator<<`
- [ ] Constructor initializing board and starting player
- [ ] Main function handling high-level game flow
- [ ] Input validation and error handling
- [ ] Win condition detection
- [ ] Draw condition detection
- [ ] Tested with various game scenarios
- [ ] Code compiles and runs correctly
- [ ] Committed and pushed to GitHub
