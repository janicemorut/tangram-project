# 3D Tangram Animation

## Project Overview
This project is a 3D tangram animation developed using C++ and OpenGL. It transforms seven coloured geometric pieces from a square arrangement into a fish shape using smooth animation and 3D modelling techniques.

## Technologies Used
- C++
- OpenGL 3.3
- GLFW
- GLEW
- GLSL (Vertex and Fragment Shaders)

## Features
- Seven coloured tangram pieces.
- Automatic animation from a square into a fish.
- 3D extrusion to give the pieces depth.
- Perspective projection.
- Camera rotation using keyboard controls.
- Smooth movement and interpolation.
- Separate VAOs and VBOs for the tangram pieces.

## Controls

| Key | Action |
|---|---|
| Left Arrow | Rotate camera left |
| Right Arrow | Rotate camera right |
| Up Arrow | Rotate camera upwards |
| Down Arrow | Rotate camera downwards |

## Project Files
- `main2.cpp` – Main 3D application and animation logic.
- `vert2.glsl` – 3D vertex shader.
- `frag2.glsl` – 3D fragment shader.

## How It Works
The application creates seven tangram pieces, initially arranged as a square. After a short delay, the pieces smoothly move into a fish shape. Each piece is converted into a 3D solid using extrusion. Matrix transformations provide perspective and camera rotation.

## Purpose
The aim of this project is to demonstrate programming skills and understanding of 3D graphics, geometric transformations, animation and OpenGL rendering.
