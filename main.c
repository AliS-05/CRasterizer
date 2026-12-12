#include "main.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define screenWidth 800
#define screenHeight 800

float fps = 240.0;

void draw_pixel(int xPos, int yPos, Color color){
	if((xPos >= screenWidth || xPos <= 0) || (yPos >= screenHeight || yPos <= 0)){
		return;
	}
	DrawPixel(xPos, yPos, color);
}

void draw_pixel_thickness(int x, int y, int radius, Color color){
	for(int r = 0; r < radius; r++){
		for(int i = x; i < x + radius; i++){
			draw_pixel(i, y + r, color);
		}   
	}
}

void draw_line(int startX, int startY, int endX, int endY, Color color){
	int dx = endX - startX;
	int dy = endY - startY;

	int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

	if(steps == 0){
		draw_pixel(startX, startY, color);
		return;
	}

	float slopeX = (float)dx / steps;
	float slopeY = (float)dy / steps;

	for(int i = 0; i <= steps; i++){
		draw_pixel((int)(startX + slopeX * i), (int)(startY + slopeY * i), color);
	}
}

//always use xN yN not startX or startY
void draw_triangle_wire(int x0, int y0, int x1, int y1, int x2, int y2, Color color){
	int area2 = (x1 - x0) * (y2 - y0) - (y1 - y0) * (x2 - x0);
	if (area2 == 0) return; // 'collinear', not a valid triangle
	draw_line(x0, y0, x1, y1, color);
	draw_line(x1, y1, x2, y2, color);
	draw_line(x2, y2, x0, y0, color);
}

//fill version
void draw_triangle(int x0, int y0, int x1, int y1, int x2, int y2, Color color){
	//draw_triangle_wire(x0, y0, x1, y1, x2, y2, color);

	Point top_point;
	if(y0 >= y1 && y0 >= y2){
		top_point = (Point){ .x = x0, .y = y0 };
	} else if (y1 >= y0 && y1 >= y2){
		top_point = (Point){ .x = x1, .y = y1 };
	} else {
		top_point = (Point){ .x = x2, .y = y2 };
	}

	Point bottom_point;
	if(y0 <= y1 && y0 <= y2){
		bottom_point = (Point){ .x = x0, .y = y0 };
	} else if (y1 <= y0 && y1 <= y2){
		bottom_point = (Point){ .x = x1, .y = y1 };
	} else {
		bottom_point = (Point){ .x = x2, .y = y2 };
	}

	Point mid_point = {
		.x = x0 + x1 + x2 - top_point.x - bottom_point.x,
		.y = y0 + y1 + y2 - top_point.y - bottom_point.y
	};

	int dx = mid_point.x - top_point.x;
	int dy = mid_point.y - top_point.y;

	float top_mid_slope = (float)(mid_point.x - top_point.x) / (float)(mid_point.y - top_point.y);

	float top_bottom_slope = (float)(bottom_point.x - top_point.x) / (float)(bottom_point.y - top_point.y);

	float bottom_mid_slope = (float)(bottom_point.x - mid_point.x) / (float)(bottom_point.y - mid_point.y);

	//int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
	int step = 1;
	//top half
	for(int i = top_point.y; i > mid_point.y; i--){
		//x2 = x1 + (y2 - y1) / m
		draw_line((int)(top_point.x + ((i - top_point.y) * top_bottom_slope)), i, (int)(top_point.x + ((i - top_point.y) * top_mid_slope)), i, color);
		step++;
	}

	//bottom half
	for(int i = mid_point.y; i > bottom_point.y; i--){
		draw_line((int)(mid_point.x + ((i - mid_point.y) * bottom_mid_slope)), i, (int)(top_point.x + (i - top_point.y) * top_bottom_slope), i, color);
	}

}

void draw_triangle_points(Point p0, Point p1, Point p2, Color color){
	//draw_triangle_wire(x0, y0, x1, y1, x2, y2, color);

	Point top_point;
	if(p0.y >= p1.y && p0.y >= p2.y){
		top_point = (Point){ .x = p0.x, .y = p0.y };
	} else if (p1.y >= p0.y && p1.y >= p2.y){
		top_point = (Point){ .x = p1.x, .y = p1.y };
	} else {
		top_point = (Point){ .x = p2.x, .y = p2.y };
	}

	Point bottom_point;
	if(p0.y <= p1.y && p0.y <= p2.y){
		bottom_point = (Point){ .x = p0.x, .y = p0.y };
	} else if (p1.y <= p0.y && p1.y <= p2.y){
		bottom_point = (Point){ .x = p1.x, .y = p1.y };
	} else {
		bottom_point = (Point){ .x = p2.x, .y = p2.y };
	}

	Point mid_point = {
		.x = p0.x + p1.x + p2.x - top_point.x - bottom_point.x,
		.y = p0.y + p1.y + p2.y - top_point.y - bottom_point.y
	};

	int dx = mid_point.x - top_point.x;
	int dy = mid_point.y - top_point.y;

	float top_mid_slope = (float)(mid_point.x - top_point.x) / (float)(mid_point.y - top_point.y);

	float top_bottom_slope = (float)(bottom_point.x - top_point.x) / (float)(bottom_point.y - top_point.y);

	float bottom_mid_slope = (float)(bottom_point.x - mid_point.x) / (float)(bottom_point.y - mid_point.y);

	//int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
	int step = 1;
	//top half
	for(int i = top_point.y; i > mid_point.y; i--){
		//x2 = x1 + (y2 - y1) / m
		draw_line((int)(top_point.x + ((i - top_point.y) * top_bottom_slope)), i, (int)(top_point.x + ((i - top_point.y) * top_mid_slope)), i, color);
		step++;
	}

	//bottom half
	for(int i = mid_point.y; i > bottom_point.y; i--){
		draw_line((int)(mid_point.x + ((i - mid_point.y) * bottom_mid_slope)), i, (int)(top_point.x + (i - top_point.y) * top_bottom_slope), i, color);
	}

}


//key formula for projection is x' = x/z , y' = y/z
Point project_point(Vec3 v){
	//old x , old y
	float ox = v.x / v.z;
	float oy = v.y / v.z;

	//given a point x,y with range(-1,1) -> (0,2) -> (0,1) -> (0,w/h)
	return (Point){ 
		((ox + 1) / 2) * screenWidth ,
		(1 - (oy + 1) / 2) * screenHeight
	};
	//return (Point){ .x = (int)(v.x / v.z), .y = (int)(v.y / v.z)};
}

void painters_alg(Vec3* vertices, int num_verts){
	
}

//triangle fan method
void draw_face_fill(Face* f){
	
	Vec3 anchor_vec = f->vertices[0];

	for(int v = 1; v < f->num_vertices - 1; v++){
		Vec3 a = f->vertices[v];
		Vec3 b = f->vertices[v+1];

		if(anchor_vec.z < 0.1f || a.z < 0.1f || b.z < 0.1f)
			continue;
		
		//unfortunately wasted computation but idk how else to check all three conditions without introducing some other graphical error
		Point anchor_point = project_point(anchor_vec);
		Point p = project_point(a);
		Point next = project_point(b);
		
		draw_triangle_points(anchor_point, p, next, f->material);

	}
}

void draw_face(Face* f){
	for(int v = 0; v < f->num_vertices; v++){
		Vec3 a = f->vertices[v];
		Vec3 b = f->vertices[(v+1)%f->num_vertices];
		
		//divide by zero check
		if(a.z < 0.1f || b.z < 0.1f)
			continue;

		Point p = project_point(a);
		Point next = project_point(b);

		draw_line(p.x, p.y, next.x, next.y, RED);
		draw_pixel_thickness(p.x, p.y, 3, RED);
	}
}

void draw_obj(Object* obj){
	int len = obj->num_faces;
	for(int i = 0; i < len; i++){
		draw_face(&obj->faces[i]);
	}
}

void draw_obj_fill(Object* obj){
	int len = obj->num_faces;
	for(int i = 0; i < len; i++){
		draw_face_fill(&obj->faces[i]);
	}
}

void draw_scene(Scene* s){
	for(int o = 0; o < s->num_objects; o++){
		draw_obj_fill(&s->objects[o]);
	}
}

//NOTE untested
void translate_obj(Object* obj, int t_x, int t_y, int t_z){
	for(int i = 0; i < obj->num_faces; i++){
		Face f = obj->faces[i];
		for(int v = 0; v < f.num_vertices; v++){

			Vec3 old_point = f.vertices[v];

			Vec3 new_point = {
				.x = old_point.x + t_x,
				.y = old_point.y + t_y,
				.z = old_point.z + t_z
			};

			f.vertices[v] = new_point;
		}
	}
}

//x = 0, y = 1, z = 2 for axis , maybe add an enum later
void rotate_obj(Object* obj, int axis, float theta){
	//switch on axis, use rotation matrix
	//for a rotation about the xy plane

	switch(axis){
		//rotate about x axis on yz plane
		case 0: {
				int len = obj->num_faces;
				for(int i = 0; i < len; i++){
					Face* f = &obj->faces[i];
					for(int v = 0; v < f->num_vertices; v++){

						Vec3 old_point = f->vertices[v];

						Vec3 new_point = {
							.x = old_point.x,
							.y = old_point.y * cos(theta) - old_point.z * sin(theta),
							.z = old_point.y * sin(theta) + old_point.z * cos(theta),
						};

						f->vertices[v] = new_point;
					}
				}
				break;
			}
		//rotate about y axis on xz plane
		case 1: {
				int len = obj->num_faces;
				for(int i = 0; i < len; i++){
					Face* f = &obj->faces[i];
					for(int v = 0; v < f->num_vertices; v++){

						Vec3 old_point = f->vertices[v];

						Vec3 new_point = {
							.x = old_point.x * cos(theta) - old_point.z * sin(theta) ,
							.y = old_point.y,
							.z = old_point.x * sin(theta) + old_point.z * cos(theta),
						};

						f->vertices[v] = new_point;
					}
				}
				break;
			}
		//rotate about z axis on xy plane. 
		case 2: {
				int len = obj->num_faces;
				for(int i = 0; i < len; i++){
					Face* f = &obj->faces[i];
					for(int v = 0; v < f->num_vertices; v++){

						Vec3 old_point = f->vertices[v];

						Vec3 new_point = {
							.x = old_point.x * cos(theta) - old_point.y * sin(theta) ,
							.y = old_point.x * sin(theta) + old_point.y * cos(theta),
							.z = old_point.z            
						};

						f->vertices[v] = new_point;
					}
				}
				break;
			}

	}
}

int main(void) {

	InitWindow(screenWidth, screenHeight, "hi");
	
	Scene* test_scene = load_file("test_scene.obj");

	//if(cube1 == NULL || cube2 == NULL){
	//	fprintf(stderr, "NULL Pointer Received for Object, exiting... \n");
	//	exit(1);
	//}

	Camera3D camera = { 0 };
	camera.position = (Vector3){ 10.0f, 10.0f, 10.0f }; // Camera position
	camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };      // Camera looking at point
	camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
	camera.fovy = 45.0f;                                // Camera field-of-view Y
	camera.projection = CAMERA_PERSPECTIVE;             // Camera projection type

	Vector3 cubePosition = { 0.0f, 0.0f, 0.0f };

	//DisableCursor();                    

	SetTargetFPS(fps);                   
	float dt = (float)1 / (float)fps;
	printf("%.6f\n", dt);
	float dz = 1;

	// Main game loop
	while (!WindowShouldClose()){
		//UpdateCamera(&camera, CAMERA_FREE);

		BeginDrawing();
		ClearBackground(BLACK);

		dz += 1 * dt;
		
		draw_scene(test_scene);

		EndDrawing();
	}

	CloseWindow(); 
	return 0;
}
