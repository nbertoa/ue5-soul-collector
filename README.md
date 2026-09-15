# Soul Collector — Unreal Engine 5 C++

A third-person action game prototype built in Unreal Engine 5 using C++ and Blueprints, covering the core gameplay systems taught in the [Unreal Engine 5: The Ultimate Game Developer Course](https://www.udemy.com/course/unreal-engine-5-the-ultimate-game-developer-course/). The game features a player character who fights enemies, collects souls from slain foes, and gathers gold from breakable environment props.

📺 [Gameplay Demo on YouTube](https://www.youtube.com/watch?v=BTNspJdBqho)
📝 [Full breakdown on my blog](https://nbertoa.com/)

---

## Tech Stack

| | |
|---|---|
| **Engine** | Unreal Engine 5 |
| **Language** | C++ with Blueprint subclassing for asset configuration |
| **Plugins** | Niagara, Motion Warping, Chaos Physics, Hair Strands, UMG |
| **AI** | AIController, PawnSensing |

---

## Features

### Character System
- Abstract `ABaseCharacter` base class shared by player and enemies
- Directional hit reactions (Front / Back / Left / Right) calculated via dot and cross product
- Randomized death montage selection mapped to `EDeathPose`
- `UAttributeComponent` managing Health, MaxHealth, Stamina, MaxStamina, Gold, and Soul counts

### Player Character
- Third-person movement with spring arm camera
- Legacy input system: Move, Turn, LookUp, Jump, Attack, Dodge, Equip, Drop
- Passive health and stamina recovery while unoccupied
- Dodge with stamina consumption and full invincibility frames during the dodge montage
- Equip / Unequip montage flow with socket swapping (`WeaponSocket` ↔ `SpineSocket`)
- `ECharacterState` and `EActionState` driving animation and input guards

### Weapon System
- `AWeapon` attaches to character sockets via `FAttachmentTransformRules`
- Box trace hit detection (`WeaponBoxTraceStart` → `WeaponBoxTraceEnd`) during attack animations via `AnimNotify`
- Per-swing actor deduplication to prevent multi-hit on the same target
- Enemy-vs-enemy friendly fire prevention
- Blueprint `CreateFields` event for Chaos field system destruction effects
- One-handed and two-handed weapon types via `EWeaponType`

### Enemy AI
- State machine: Patrolling → Chasing → Attacking → Engaging → Dead
- `PawnSensingComponent` for line-of-sight player detection
- Two patrol modes: Loop and Back-and-Forth, configurable per instance in the level
- `MotionWarpingComponent` for translation and rotation warping toward the combat target during attacks
- Randomized attack delay timer between `AttackMinDelayTime` and `AttackMaxDelayTime`
- Spawns a weapon on `BeginPlay` and drops a soul on death

### Items
- `AItem` base class with sine-wave hover animation (configurable Amplitude and Frequency)
- `ASoul`: drifts upward after spawn, target height determined by downward line trace against world geometry
- `ATreasure`: spawned from breakable actors, adds gold to the player on pickup
- Niagara pickup effects and spatial audio on collection

### Breakable Actors
- `ABreakableActor` uses `UGeometryCollectionComponent` (Chaos) for physical destruction
- `IHitInterface` dispatch from weapon box trace triggers the break
- Single-hit guard (`bBroken`) prevents double processing
- Spawns a random treasure from a configurable pool on break

### HUD
- `APlayerHUD` creates and owns `UPlayerOverlay` on `BeginPlay`
- Overlay displays Health bar, Stamina bar, Gold count, and Soul count
- Enemy health bars via `UHealthBarComponent` (world-space widget component), shown only while the enemy is in combat
- All widget bindings use `meta = (BindWidget)` for compile-time safety

---

## Project Structure

```
SoulCollector/
├── Config/
│   ├── DefaultEngine.ini          # World Partition, Lumen, VSM settings
│   ├── DefaultInput.ini           # Legacy axis and action mappings
│   └── DefaultGame.ini
├── Source/
│   └── SoulCollector/
│       ├── Characters/
│       │   ├── BaseCharacter       # Abstract base (attributes, hit, attack, death)
│       │   ├── PlayerCharacter     # Input, dodge, equip, HUD, recovery
│       │   └── PlayerAnimInstance  # Animation BP driver (speed, state, death pose)
│       ├── Enemy/
│       │   └── Enemy               # AI state machine, patrol, sensing, warping
│       ├── Items/
│       │   ├── Item                # Hover animation, sphere overlap, effects
│       │   ├── Soul                # Drift-to-floor, player collection
│       │   ├── Treasure            # Gold pickup
│       │   └── Weapons/
│       │       └── Weapon          # Box trace hit detection, attach/detach
│       ├── Components/
│       │   └── AttributeComponent  # Health, Stamina, Gold, Souls
│       ├── Breakable/
│       │   └── BreakableActor      # Chaos destruction, treasure spawn
│       ├── HUD/
│       │   ├── PlayerHUD           # HUD class, overlay lifetime
│       │   ├── PlayerOverlay       # Health, Stamina, Gold, Soul widgets
│       │   ├── HealthBarComponent  # World-space enemy health bar
│       │   └── HealthBarWidget     # Progress bar UMG widget
│       ├── Interfaces/
│       │   └── HitInterface        # BlueprintNativeEvent GetHit
│       ├── Pawns/
│       │   └── BirdPawn            # Floating pawn used for fly-through
│       └── Utils/
│           └── DebugUtils          # Static draw helpers and logging
└── SoulCollector.uproject
```

---

## Getting Started

1. Clone the repository:
   ```bash
   git clone https://github.com/nbertoa/ue5-soul-collector.git
   ```
2. Right-click `SoulCollector.uproject` and select **Generate Visual Studio project files**.
3. Open the solution in Visual Studio 2022 (or Rider) and build the **Development Editor** configuration.
4. Open `SoulCollector.uproject` in Unreal Engine 5.

---

## Learning Source

Built following the [Unreal Engine 5: The Ultimate Game Developer Course](https://www.udemy.com/course/unreal-engine-5-the-ultimate-game-developer-course/) as a structural foundation, with my own C++ implementation throughout.

---

## About

**Nicolás Bertoa** — Senior R&D Prototyping Engineer with 15+ years of professional experience, including R&D work for DreamWorks Animation and Sony Interactive Entertainment. Focused on Unreal Engine, C++, real-time systems, and technical prototyping.

🌐 [Portfolio](https://nbertoa.com/) | 🎬 [Demo Reels](https://nbertoa.com/demo-reels/)

---

## License

This project is for educational and portfolio purposes.