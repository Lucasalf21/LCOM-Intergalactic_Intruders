# Intergalactic Intruders

An arcade-style space shooter written in C for the FEUP Computer Laboratory course. Move the ship around asteroids and shoot enemies to earn points.

**Team** · Gabriel Moura, Tiago Sousa, Lucas Alfonsi, and Miguel Sousa.

## Key Features

- **Interrupt-driven input** reads keyboard and mouse events through the course’s MINIX device interfaces.
- **Timer-driven gameplay** uses hardware timer events for frame updates and enemy spawning.
- **Low-level rendering** draws XPM sprites and the HUD through a VBE graphics mode. [Device code](src/devices/) · [Game code](src/game/)

## Run in the course VM

The project depends on the FEUP LCOM MINIX image with LCF and `minix.lcom.mk`. In that environment, run:

```bash
cd src
make
lcom_run proj
```

Use the left mouse button to choose **Start Game** or **Rules**. Move with **WASD** and click the left mouse button to shoot. **Esc** returns to the prior screen or exits, depending on the current screen.

The [project report](doc/Intergalactic%20Intruders%20Relat%C3%B3rio.pdf) includes screenshots and describes the device interfaces. [Generated API documentation](src/html/index.html) is also included.
