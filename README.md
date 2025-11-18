# Dungeon Escape

A first-person puzzle game built with Unreal Engine featuring interactive items, lock mechanisms, pressure plates, and moving platforms. Navigate through dungeons by collecting items, solving puzzles, and using the environment to progress.

## Overview

Dungeon Escape is a C++ Unreal Engine project that combines first-person exploration with puzzle-solving mechanics. Players must collect items, interact with locks, activate pressure plates, and manipulate moving platforms to escape the dungeon.

## Features

### Core Gameplay
- **First-Person Character Controller**: Smooth movement and looking controls using Unreal's Enhanced Input System
- **Item Collection System**: Pick up collectible items and manage an inventory
- **Lock & Key Mechanics**: Place and retrieve keys from locks to activate mechanisms
- **Interaction System**: Ray-cast based interaction with configurable distance and sphere radius
- **Pressure Plate System**: Weight-based activation that tracks multiple activators
- **Moving Platform System**: Timed platform movement triggered by various mechanisms

### Technical Features
- **Enhanced Input System**: Modern input handling with action mappings
- **Component-Based Architecture**: Modular design with reusable components
- **Custom Camera Manager**: Configurable pitch limits for first-person view
- **Debug Visualization**: Visual debugging for interaction rays and collision spheres
- **Tag-Based Detection**: Efficient actor identification using gameplay tags

## Game Mechanics

### Interaction System
The player can interact with objects in the world using a sphere-cast system:
- Configurable interaction distance (default: 300 units)
- Sphere radius for more forgiving interactions (default: 30 units)
- Visual debug lines to show interaction range

### Collectable Items
- Items can be picked up and stored in the player's inventory
- Each item has a unique name identifier
- Items are destroyed when collected

### Lock Mechanism
- Locks can store a single key item
- Players can place matching keys from their inventory
- Keys can be retrieved from locks when needed
- Locks trigger connected movers when activated
- Visual feedback shows key placement status

### Trigger & Mover System
- **Triggers**: Can be activated by locks or pressure plates
- **Movers**: Smoothly interpolate objects between positions
- **Pressure Plates**: Activate when objects with the "PressurePlateActivator" tag overlap
- Supports multiple activators with proper counting

## Project Structure

```
DungeonEscape/
├── Source/
│   └── DungeonEscape/
│       ├── DungeonEscapeCharacter.h/cpp      # Player character controller
│       ├── DungeonEscapePlayerController.h/cpp # Input mapping setup
│       ├── DungeonEscapeCameraManager.h/cpp   # Camera pitch constraints
│       ├── DungeonEscapeGameMode.h/cpp        # Game mode configuration
│       ├── CollectableItem.h/cpp              # Pickup item actor
│       ├── Lock1.h/cpp                        # Lock mechanism
│       ├── Mover1.h/cpp                       # Movement component
│       ├── TriggerComponent.h/cpp             # Trigger logic
│       └── DungeonEscape.Build.cs             # Build configuration
```

## Requirements

- Unreal Engine 5.x (with Enhanced Input System)
- C++ compiler (Visual Studio 2019/2022 for Windows, Xcode for macOS)
- Dependencies:
  - Core
  - CoreUObject
  - Engine
  - InputCore
  - EnhancedInput
  - AIModule
  - StateTreeModule
  - GameplayStateTreeModule
  - UMG

## Setup

1. Clone this repository
2. Right-click the `.uproject` file and select "Generate Visual Studio project files"
3. Open the generated solution file
4. Build the project in Development Editor configuration
5. Launch the project through the Unreal Editor

## Usage

### Setting Up a Collectable Item
1. Place a `CollectableItem` actor in your level
2. Set the `ItemName` property to identify the item
3. Ensure the actor has the "CollectableItem" tag (automatically added)

### Creating a Lock Mechanism
1. Place a `Lock1` actor in your level
2. Set the `KeyItemName` to match a collectable item
3. Configure the `KeyItemMesh` to visualize the key
4. Link the lock's `TriggerComp` to a mover actor

### Setting Up Pressure Plates
1. Add a `TriggerComponent` to an actor
2. Enable `IsPressurePlate` in the component properties
3. Set the `MoverActor` reference to the object you want to move
4. Tag objects that should activate the plate with "PressurePlateActivator"

### Configuring Movers
1. Add a `Mover1` component to any actor you want to move
2. Set the `MoveOffset` vector (how far to move)
3. Set the `MoveTime` (how long the movement takes)
4. The mover will be controlled by triggers or locks

### Player Input Setup
The character uses Enhanced Input with the following default actions:
- **Move Action**: WASD / Left Stick - Character movement
- **Look Action**: Mouse / Right Stick - Camera rotation
- **Jump Action**: Space / A Button - Jump
- **Interact Action**: E / X Button - Interact with objects

## Code Highlights

### Interaction System
The player uses a sphere-sweep collision check to detect interactive objects:
- Casts from the camera position forward
- Uses a custom collision channel (ECC_GameTraceChannel2)
- Provides visual debugging with debug lines and spheres

### Inventory Management
Simple string-based inventory system:
- Items stored as FString array
- Add items when collected
- Remove items when placed in locks
- Check inventory before allowing lock interactions

### Pressure Plate Logic
Smart activation counting:
- Tracks number of overlapping activators
- Only triggers when first activator enters
- Only deactivates when last activator leaves
- Prevents flickering with multiple objects

### Smooth Movement
Movers use constant-speed interpolation:
- Calculates speed based on distance and time
- Uses `FMath::VInterpConstantTo` for smooth motion
- Returns to start position when deactivated

## Configuration Examples

**Simple Moving Platform:**
```cpp
MoveOffset: (0, 0, 500)  // Move up 500 units
MoveTime: 4.0            // Takes 4 seconds
```

**Pressure Plate Door:**
- Set `IsPressurePlate` to true
- Link to door with Mover component
- Tag player or objects with "PressurePlateActivator"

**Key-Lock Puzzle:**
- Create collectable with `ItemName: "GoldKey"`
- Create lock with `KeyItemName: "GoldKey"`
- Link lock to mover for door or platform

## Contributing

Feel free to submit issues, fork the repository, and create pull requests for improvements or bug fixes.

## License

Copyright Epic Games, Inc. All Rights Reserved.

This project is provided as-is for educational and development purposes.

## Acknowledgments

Built with Unreal Engine's powerful C++ framework and Enhanced Input System.
