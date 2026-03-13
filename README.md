# Aircraft Simulation (C++ + Emscripten)

## Overview
This project is a **browser-based aircraft simulation** written in **C++** and compiled to **WebAssembly using Emscripten**. The simulation demonstrates core **Object-Oriented Programming (OOP)** principles while allowing interaction from **JavaScript**.

The C++ simulation engine manages aircraft movement and behavior, while JavaScript can control the simulation through exported functions. This makes the project useful for learning **C++ OOP design, WebAssembly integration, and C++–JavaScript interoperability**.

---

## Features
- Aircraft movement simulation using a 2D coordinate system
- Modular **C++ class-based architecture**
- Interaction with the simulation through **JavaScript**
- Real-time updates via exported WebAssembly functions
- Demonstrates fundamental **OOP principles**
- Compiled to run in the browser using **Emscripten**

---

## OOP Concepts Used

### Encapsulation
Each class manages its own internal state and behavior.

Example:
- `Vector2D` stores position data.
- `Entity` manages shared properties like position and velocity.

### Inheritance
`Aircraft` inherits from the base `Entity` class.


This allows aircraft to reuse common functionality while adding specialized behavior.

### Polymorphism
Entities can define their own behavior for shared methods such as:

- `update()`
- `move()`

Different entities can implement these functions differently.

### Abstraction
The simulation exposes only necessary functions to JavaScript while hiding internal C++ logic.

---

## Project Structure
project-root                    
│             
├── main.cpp # Simulation entry point                
├── Vector2D.h # 2D vector class             
├── Entity.h # Base entity class            
├── Aircraft.h # Aircraft class derived from Entity         
│             
├── simulation.js # JavaScript interaction logic         
├── index.html # Browser UI               
│             
└── README.md            


### Class Overview

**Vector2D**
- Handles 2D position and movement calculations.

**Entity**
- Base class for objects in the simulation.
- Contains position and velocity.

**Aircraft**
- Derived class representing an aircraft.
- Implements aircraft-specific behavior.

---

## Compilation with Emscripten

To compile the C++ simulation to WebAssembly, use **Emscripten**.

### Install Emscripten
Follow official setup instructions:
https://emscripten.org/docs/getting_started/downloads.html

### Compile the Project

```bash
em++ main.cpp -o simulation.js \
-s WASM=1 \
-s EXPORTED_FUNCTIONS="['_updateSimulation','_getAircraftX','_getAircraftY','_holdAircraft','_resumeAircraft']" \
-s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']"

Exported Functions

The following C++ functions are exported for JavaScript interaction:

Function	Description
updateSimulation()	Updates the simulation state
getAircraftX()	Returns the aircraft's X position
getAircraftY()	Returns the aircraft's Y position
holdAircraft()	Pauses aircraft movement
resumeAircraft()	Resumes aircraft movement

These functions are accessible from JavaScript via Emscripten.
