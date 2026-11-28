# 🎄 Nightmare before Christmas Eve

A 2D lane-defense game built from scratch in **C++** with **modern OpenGL (4.3 Core)**, created as a Computer Graphics project.

> *Christmas Eve… the clock strikes twelve. The decorations have been cursed!*
> Deploy defenders across three snowy lanes and **protect the Everlight Tree** from waves of cursed enemies before they breach the village.

<!-- Add a screenshot or GIF of the game here -->
<!-- ![Gameplay](docs/gameplay.png) -->

---

## ✨ Features

- **Opening cutscene** that sets up the story before the battle begins
- **3-lane battlefield** with lane hovering, selection and per-lane troop placement
- **3 troop types**, each with its own rendering and combat logic
  - 🗡️ **Melee** – fast frontline fighter that attacks enemies up close
  - 🏹 **Ranged** – fires arrows at enemies down the lane
  - 🛡️ **Defense** – stationary wall with high health that you place anywhere in a lane
- **3 enemy types** (Easy, Medium, Hard) with different health, speed and attacks
  - Easy enemies throw **high** projectiles → **duck** to dodge
  - Medium enemies throw **low** projectiles → **jump** to dodge
  - Hard enemies are faster, tougher melee attackers
- **Wave system** – survive 3 waves of increasing difficulty to win
- **Coin economy & progression** – defeated enemies drop coins; buy more troops and unlock new cards
- **Damage feedback** – troops visually show damage through shaders, with health shown above each unit
- **Menus** – main menu, pause, win / lose screens, controls and credits
- Fully **procedural graphics** – everything (trees, snowbanks, fence, home base, characters) is drawn with OpenGL primitives and custom shaders, with no image assets

---

## 🎮 How to Play

1. Press **START** on the main menu and watch the opening cutscene.
2. **Click a lane** to select it (it turns green).
3. **Click a troop card** at the top-left to place that troop in the selected lane.
   - For a **Defense** troop, click again inside the lane to choose where to place it.
4. Collect the **coins** dropped by defeated enemies to buy more troops.
5. Use **jump** and **duck** to make your troops in the selected lanes dodge enemy projectiles.
6. Defeat all **3 waves** to win. If any enemy reaches the home base, the village is lost!

### Controls

| Input | Action |
|-------|--------|
| **Left Click** (lane) | Select / deselect a lane |
| **Left Click** (card) | Place a troop in the selected lane |
| **W** / **↑** | Jump (troops in selected lanes) |
| **S** / **↓** | Duck (troops in selected lanes) |
| **R** | Restart (when paused, or after winning / losing) |
| **ESC** | Pause / back to menu / exit |

### Economy

| Troop | Cost | Unlock condition |
|-------|------|------------------|
| Melee | 10 coins | Available from the start |
| Ranged | 20 coins | After buying 3 Melee troops |
| Defense | 30 coins | After buying 3 Melee troops |

You start each game with **40 coins**.

---

## 🛠️ Built With

- **C++** (Visual Studio 2022, MSVC v143)
- **OpenGL 4.3 Core Profile**
- [**GLFW**](https://www.glfw.org/) – window, input and OpenGL context
- [**GLAD**](https://glad.dav1d.de/) – OpenGL function loader
- [**GLM**](https://github.com/g-truc/glm) – vector and matrix math
- [**FreeType**](https://freetype.org/) (via **vcpkg**) – text rendering

---

## 🚀 Getting Started

### Requirements

- Windows 10/11
- [Visual Studio 2022](https://visualstudio.microsoft.com/) with the **Desktop development with C++** workload
- A GPU / driver that supports **OpenGL 4.3**
- [vcpkg](https://vcpkg.io/) (manifest mode) for FreeType

### Build & Run

1. Clone the repository:
   ```bash
   git clone https://github.com/janahazem01/2D-game-Nightmare-before-Christmas-Eve.git
   ```
2. Open `Template/Template.sln` in Visual Studio 2022.
3. Make sure vcpkg integration is enabled (`vcpkg integrate install`) so FreeType from `vcpkg.json` is restored automatically.
4. Select the **x64** platform and a **Debug** or **Release** configuration.
5. Press **F5** to build and run.

GLFW, GLAD and GLM are already included in the repository (`Template/External`, `Template/include`, `Template/lib`, `Template/glm`).

---

## 📁 Project Structure

```
Template/
├── main.cpp                 # Game loop, state handling, rendering order
├── lane.cpp / .h            # Lane layout and hit-testing
├── input.cpp / .h           # Mouse / keyboard input, lane selection, jump & duck
├── player.cpp / .h          # Troop spawning, movement, shared troop rendering
├── melee.cpp / .h           # Melee troop graphics and attacks
├── ranged.cpp / .h          # Ranged troop graphics, arrows and attacks
├── defense.cpp / .h         # Defense troop graphics and placement
├── placement.cpp / .h       # Placing troops in selected lanes
├── Enemy.cpp / .h           # Enemy types, AI, projectiles and combat
├── EnemyRender.h            # Enemy and projectile rendering
├── WaveManager.cpp / .h     # Wave spawning and win condition
├── Collectible.cpp / .h     # Coin drops and pickup
├── ProgressionManager.*     # Game states, coins, card unlocks
├── cutscene.cpp / .h        # Opening story cutscene
├── menus.cpp / .h           # Main, pause, win/lose, controls and credits menus
├── ui.cpp / .h              # HUD, cards, home base and scenery drawing
├── TextRenderer.cpp / .h    # On-screen text rendering
├── collision.h              # Collision helpers
├── External/ include/ lib/  # GLFW & GLAD
├── glm/                     # GLM math library
└── vcpkg.json               # FreeType dependency
