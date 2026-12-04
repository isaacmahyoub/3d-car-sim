# 3D Car Simulation
A 3D interactive car simulation built using C++ and OpenGL (GLUT). The project implements fundamental computer graphics concepts including hierarchical modeling, lighting, smooth shading, transformations, and custom physics-based collision resolution.


## Key Features
* **Dual Engine Modes:** Supports both Absolute Motion (player car moves forward) and Relative Motion (scenery moves backward to create a motion illusion).
* **Dynamic Traffic Generation:** Infinite road system with procedural rendering of lane lines, street lamps, and randomized computer-controlled vehicles.
* **Physics & Bounded Collision:** Detects front-end collisions with NPC traffic and enforces a speed-lock mechanism to prevent mesh penetration.
* **Lighting System:** Implements Ambient, Diffuse, and Specular properties interacting smoothly with 3D primitives.

## Controls
* `Spacebar` : Pause / Resume Simulation
* `W` / `w` : Accelerate (Increase Reference Speed)
* `S` / `s` : Brake / Slow Down
* `A` / `a` : Steer Left (Within Road Boundaries)
* `D` / `d` : Steer Right (Within Road Boundaries)
* `ESC` : Exit Application

## Technical Implementation Details
* **Hidden Surface Removal:** Fully enabled via `GL_DEPTH_TEST`.
* **Shading Model:** `GL_SMOOTH` for realistic color interpolation.
* **Primitives Used:** Scaled Cubes for car chassis/lamp posts, Spheres for light bulbs/wheel hubs, and Toruses for rubber tires.



## 👥 Project Contributors

We would like to thank everyone who contributed to this project.

<table align="center">
  <tr>
    <td align="center">
      <a href="https://github.com/isaacmahyoub">
        <img src="https://github.com/isaacmahyoub.png" width="100px;" alt="Isaac"/>
        <br />
        <b>Isaac Mahyoub</b>
      </a>
    </td>
    <td align="center">
      <a href="https://github.com/muayad-abdalghani">
        <img src="https://github.com/muayad-abdalghani.png" width="100px;" alt="Muayad"/>
        <br />
        <b>Muayad Abdulghani</b>
      </a>
    </td>
  </tr>
</table>
