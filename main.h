#pragma once

#include "raylib.h"

typedef struct {
	int x;
	int y;
} Point;

typedef struct {
	float x;
	float y;
	float z;
} Vec3;

//a face is simply a collection of vertices
typedef struct {
	Vec3* vertices;
	int num_vertices;
	Color material;
} Face;

typedef struct {
	Face* faces;
	int num_faces;
} Object;

typedef struct {
	Object* objects;
	int num_objects;
} Scene;

Scene* load_file(char* filename);
