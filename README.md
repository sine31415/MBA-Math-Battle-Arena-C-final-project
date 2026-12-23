
<div align="center">

# Math Battle Arena (MBA)

### Fight with skill. Survive with knowledge.

![Version](https://img.shields.io/badge/Version-v0.2.1-brightgreen)
![C++](https://img.shields.io/badge/C++-17-00599C?logo=cplusplus)
![Framework](https://img.shields.io/badge/Framework-C++%2FCLI-purple)
![Platform](https://img.shields.io/badge/Platform-Windows-blue)
![IDE](https://img.shields.io/badge/IDE-Visual%20Studio%202022-5C2D91)

**National Central University**  
Department of Mathematics  
Programming Languages and Applications — Final Project, 2026

</div>

---

## About the Game

**Math Battle Arena (MBA)** is a 2D action game that integrates real-time combat with mathematical problem-solving.

Players must survive multiple enemy waves, collect resources, upgrade weapons, and solve calculus problems to obtain rewards. The ultimate objective is to defeat the final boss.

The project demonstrates object-oriented programming, modular software design, game state management, mathematical modeling, and graphical user interface development using C++.


## Gameplay Showcase

Explore the arena, upgrade your weapons, solve mathematical challenges,
and defeat the final boss.

<table>
  <tr>
    <td width="50%" align="center">
      <h3>Arena Combat</h3>
      <img width="100%" alt="Arena Combat" src="https://github.com/user-attachments/assets/a091c362-c26f-41b0-b016-34424f505eb0" />
      <p>Real-time battles against enemy waves.</p>
    </td>
    <td width="50%" align="center">
      <h3>Shop System</h3>
      <img width="100%" alt="Shop System" src="https://github.com/user-attachments/assets/f0f706d6-3f18-4b4e-8762-7c6b0ffff4a3" />
      <p>Purchase weapons and upgrade your abilities.</p>
    </td>
  </tr>
  <tr>
    <td width="50%" align="center">
      <h3>Mathematical Chests</h3>
      <img width="100%" alt="Mathematical Chest" src="https://github.com/user-attachments/assets/ae394d99-e8c8-4eaf-8f1d-545052d27090" />
      <p>Solve calculus problems to earn rewards.</p>
    </td>
    <td width="50%" align="center">
      <h3>Boss Battle</h3>
      <img width="100%" alt="Boss Battle" src="https://github.com/user-attachments/assets/66f10552-fa29-4678-a375-db824d5edaac" />
      <p>Survive powerful attacks and meteor rain.</p>
    </td>
  </tr>
</table>

DEMO : https://youtu.be/J9JtcPLnM58

---




## Game Features

| Feature | Description |
|---|---|
| Real-time Combat | Mouse-directed melee and ranged attacks |
| Weapon System | Sword, Magic Staff, and Great Sword |
| Enemy System | Chasers, Shooters, Elites, and Boss |
| Wave System | Three enemy waves followed by a final boss |
| Boss Battle | Two-phase attacks and meteor rain |
| Mathematical Challenges | Calculus-based treasure chest quizzes |
| Shop System | Healing, weapon purchases, and upgrades |
| Player Progression | Experience, leveling, and attribute upgrades |
| Item System | Randomly positioned coins, traps, and chests |
| State Management | Ready, Running, Paused, Won, and Lost |

## Game Controls

| Input | Action |
|:---:|---|
| W | Move Up |
| A | Move Left |
| S | Move Down |
| D | Move Right |
| Left Mouse Button | Attack |
| E | Interact with Chests or Shop |
| Q | Switch Weapon |
| P | Pause or Resume |

## Weapon System

| Weapon | Attack Type | SP Cost |
|---|---|---:|
| Sword | Directional Melee Attack | 0 |
| Magic Staff | Ranged Projectile | 10 |
| Great Sword | Area Melee Attack | 18 |

Weapons can be upgraded to improve combat effectiveness.

## Mathematical Challenges

Players encounter treasure chests containing calculus questions involving:

- Differentiation
- Definite Integrals
- Limits

Correct answers grant rewards such as gold, experience, health recovery, and special bonuses.

Incorrect answers result in health loss.

## Software Architecture

The game is implemented using a modular architecture within the `MBA` namespace.

### Core Components

| Component | Responsibility |
|---|---|
| GameEngine | Central game logic and game state management |
| GameTypes | Structures, enumerations, and game data |
| GameMath | Vector operations and collision calculations |
| PlayerSystem | Movement, damage, and player progression |
| EnemySystem | Enemy behavior and boss mechanics |
| CombatSystem | Weapons, attacks, and projectile collisions |
| ChestSystem | Randomized mathematical quizzes |
| ShopSystem | Purchases and character upgrades |
| ItemSystem | Item generation and collection |
| WaveSystem | Wave progression and victory conditions |
| RenderSystem | Game scene and object rendering |
| AssetManager | Image loading, caching, and resource management |
| Form1 | Windows Forms interface and event handling |

## Mathematical Modeling

The game applies several mathematical concepts:

- Two-dimensional vector operations
- Euclidean distance
- Normalized movement vectors
- Time-step-based position updates
- Directional attacks using dot products
- Segment-circle intersection for projectile collision
- Randomized item placement
- Finite-state game control

These techniques connect mathematical concepts with practical game development.

## Project Structure

```text
MBA/
├── MathBattleArena/
│   ├── Assets/
│   ├── GameEngine.h
│   ├── GameEngine.cpp
│   ├── GameTypes.h
│   ├── GameMath.h
│   ├── PlayerSystem.cpp
│   ├── EnemySystem.cpp
│   ├── CombatSystem.cpp
│   ├── ChestSystem.cpp
│   ├── ShopSystem.cpp
│   ├── ItemSystem.cpp
│   ├── WaveSystem.cpp
│   ├── RenderSystem.cpp
│   ├── AssetManager.cpp
│   ├── Form1.h
│   └── Visual Studio project files
├── .gitignore
└── README.md
```

## Build Requirements

- Windows
- Visual Studio 2022
- MSVC v143 Build Tools
- C++17
- C++/CLI Support
- .NET Framework 4.7.2 Developer Pack

## Build and Run

1. Clone or download this repository.
2. Open the `.sln` file in the `MathBattleArena` directory.
3. Select the `Debug | x64` configuration.
4. Build the solution.
5. Press `F5` to launch the game.

Keep the `Assets` directory available relative to the application's working directory.

## Download & Play

[![Download](https://img.shields.io/badge/Download-MBA%20v0.2.1-brightgreen?style=for-the-badge&logo=windows)](https://github.com/sine31415/MBA-Math-Battle-Arena-C-final-project/releases/download/v0.2.1/MBA-v0.2.1-Windows-x64.zip)

Math Battle Arena is available as a pre-built Windows game.
No compilation or Visual Studio installation is required.

### How to Play
Visit the [Releases](https://github.com/sine31415/MBA-Math-Battle-Arena-C-final-project/releases) page.
1. Download `MBA-v0.2.1-Windows-x64.zip`.
2. Extract the ZIP file.
3. Run the executable.
4. Enjoy the game!


## Version History

| Version | Description |
|---|---|
| v0.1 | Initial game implementation |
| v0.2 | Separation of game logic into functional modules |
| v0.2.1 | Expanded gameplay, visual assets, boss mechanics, and refined game systems |

## Future Development

- Reinforcement Learning (Q-learning)
- Adaptive enemy behavior
- Dynamic difficulty adjustment
- Additional weapons and mathematical challenges
- Game balance optimization
- Automated testing

## Contributors

- [Sine](https://github.com/sine31415)
- [Stanley](https://github.com/Stanley040601)

## Acknowledgments

Developed as a final project for Programming Languages and Applications, Department of Mathematics, National Central University.

## License

Project licensing and third-party asset permissions are under review.

---

<div align="center">

**Math Battle Arena**

An intersection of mathematics, programming, and game development.

</div>

