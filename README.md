# Intergalactic Intruders

A Space Invaders-inspired arcade game developed in C for the Computer Laboratory (LCOM) course at FEUP. Pilot a spaceship, dodge indestructible asteroids and shoot down aliens as the difficulty increases.

**Team** · Gabriel Moura, Tiago Sousa, Lucas Alfonsi, and Miguel Sousa.

## Key Features

- **Interrupt-driven input:** keyboard and mouse hardware notifications control the ship, menu and projectiles.
- **Timer-driven gameplay:** a 60 Hz timer drives enemy spawning, projectile movement, collisions, and score-dependent difficulty.
- **Low-level graphics:** VBE video mode `0x115`, mapped video memory, double buffering and XPM sprites render the game and HUD.
- **Game states:** start menu, rules screen, gameplay and game-over screen with the final score.

## Project Structure

| Path | Purpose |
| --- | --- |
| [src/main.c](src/main.c) | LCF entry point and hardware interrupt loop |
| [src/devices/](src/devices/) | Keyboard, mouse, timer and graphics interfaces |
| [src/game/](src/game/) | Game logic, sprite management and rendering |
| [src/xpms/](src/xpms/) | Game artwork and UI assets |

## Run in the Course VM

The project requires the FEUP LCOM MINIX environment with the LCF library and `minix.lcom.mk`. The original source also uses the course VM's shared project path for trace and output logs. In that environment, run:

```bash
cd src
make
lcom_run proj
```

Select **Start Game** or **Rules** using the left mouse button. Move with **WASD** and click the left mouse button to shoot. Press **Esc** to return from the rules screen or quit the game.

Avoid asteroids (+50 points for each passed) and destroy aliens (+100 points). A collision ends the current game. This is an educational MINIX application, not a standalone executable for ordinary Linux, macOS or Windows; the build was not re-run outside its course environment.

## Documentation

The [project report](doc/Intergalactic%20Intruders%20Relat%C3%B3rio.pdf) includes screenshots, device interfaces and implementation details. The [generated Doxygen documentation](src/html/index.html) describes the source APIs.
