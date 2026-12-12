Kernal
Embedded
Devtooling

### Core world features (these make the sand idea real)

#### Multiple materials with different rules: 
Sand falls and piles up, water flows and levels out, stone is static, and gas rises. Each material is just a rule for how a cell moves, so this is the foundation for everything else. (both)
#### Material interactions:
Fire burns wood, water extinguishes fire, lava turns water into stone, acid dissolves things. This is where cellular automata get fun.
#### Digging and building:
Let the player remove or place cells with the mouse. Without this the sim is only something to look at. (both)
Player collision with the cell grid: Replace the hardcoded y >= 500 floor so the player stands on, walks over, and gets blocked by actual terrain, including sand that shifts under them. (both)
#### Better terrain generation:
Use noise-based generation (Perlin or simplex) with caves, layers, and ore pockets, generated per chunk on demand so the world can be effectively infinite. (both)
#### Persistence:
Save and load the world, with only modified chunks written to disk. (both)

### Gameplay features

#### Player abilities:
A pickaxe or digging tool, a placeable-material inventory, and health with damage from lava, falling, or drowning.
#### Enemies or creatures:
Simple AI that navigates terrain, or creatures that live in water or burrow through sand.
#### Explosives:
Bombs that remove and throw cells in a radius. This is a great stress test for the simulation.
#### Resources and crafting:
Mine materials and use them to build things or unlock abilities. This gives the player a goal.
#### Goal or progression:
Descend through depth layers, reach an exit, or survive hazards. Even a simple objective turns the sandbox into a game.

### Systems features (these make it a systems project)

Chunk loading and unloading around the player, with pooled memory
Multithreaded simulation using the checkerboard chunk scheme
Dirty-chunk tracking so inactive areas cost nothing
Chunk-texture rendering with per-chunk caching
Debug and profiling overlay showing frame time, sim time, active chunks, cells updated, and memory use
Stress-test mode, such as a "rain sand" or "flood the world" button, that exposes performance limits on demand
Replay system: Because a fixed-timestep sim is deterministic, you can record inputs and replay them exactly. It's an impressive feature and a good test for correctness.
Optional multiplayer: Sync the world over UDP using chunk diffs. It's hard, but it's the most advanced systems feature on this list.


- add sims
- Make gameloop and add roughlike stuff
- day and night
- walking and idle animation for sprite

---
Sand
Water
Static terrain
Destructible terrain

- Digging
- Terrain collapse
- Fluid movement
- Simple physics puzzles

---
Fire
Smoke
Oil

- Fire burns oil
- Water extinguishes fire
- Fire heats water → steam
- Smoke rises

---
Explosions
Projectiles
Enemies

- Remove pixels from terrain
- Crater generation
- Falling debris

---
Steam
- Turns water into steam

Acid
- Dissolves solids
- Creates alternate digging method

Lava
- Flows slower than water
- Ignites flammables

Gass
- Spreads through caves
- Explodes when ignited

---

Make work optimisations and more tweek sims to act more natural

> A small game with a lot of juice 

#### What makes a game roughlike

- Random dungeon generation
- Permadeath
- Turn-basedness
- Grid-basedness
- Non-Modality ("every action should be available to the player regardless of where they are in the game")
- Emergent Gameplay
- Resource Management
- Hack-and-Slash-focused gameplay
- World Exploration

What is low level and how to do low level stuff

