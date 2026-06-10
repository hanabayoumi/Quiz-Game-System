# Quiz Game System

A terminal-based quiz game built in C++ that lets users choose a topic, answer multiple-choice questions, and play against a countdown timer. This was a collaborative team project and I was responsible for putting the pieces together and building the main game loop.

---

## Project Overview
The game asks for the player's name, loads questions from a text file based on the chosen category (Math, Science, or Technology), and tracks the final score. If the player takes too long, the timer cuts them off.

## My Role: Main Integration & Core Game Loop
While my teammates built the helper functions (like the file loader, input checks, and visual menus), my job was to build the `main()` function and connect all of their separate components into a working game. 

My specific contributions include:
* **Assembling the Game Logic:** Programmed the entire gameplay sequence inside `main()`, making sure the program calls the file loader at the right time, shows the questions in order, and saves the final score properly.
* **Menu Navigation:** Built the continuous `do-while` loop and switch blocks that keep the game running smoothly, allowing users to start a quiz, view high scores, or exit without the program crashing.
* **Game Timer Link:** Integrated the time checking functions directly into the question loop, ensuring that if the total elapsed time passes the limit, the loop instantly breaks and stops the quiz.
* **Managing Project Data:** Created the arrays that hold the active questions and passing those arrays as references into our file functions to load the quiz data into memory.
