#include <iostream>
#include <fstream>
#include <cstdio>
#include <sstream>
#include <vector>
#include <cstdio>
#include <unordered_map>
//for face and object structs

extern "C" {
#include "main.h"
}

std::vector<Vec3> vertices;

std::vector<Face> faces;
int number_of_faces_in_object;

std::vector<Object> scene_objects;
int number_of_objects_in_scene;

std::unordered_map<std::string, Color> material_map;
Color current_material; //materials are just colors for now :P

Object* parse_object(std::ifstream& input_file){
	//vertices.clear();
	faces.clear();
	number_of_faces_in_object = 0;

	std::string line;
	char line_type = 'x'; //ie vertice or face
	auto v1 = 0.0f, v2 = 0.0f, v3 = 0.0f;

	while(std::getline(input_file, line)){
		if(line[0] == 'u'){
			std::cout << "Loading Material ... \n";
			std::stringstream quickstream{line};
			std::string mat;
			quickstream >> mat; //usemtl
			quickstream >> mat; //material name
			std::cout << "Trying to find material: " << mat  << "\n";
			current_material = material_map.find(mat)->second;
			std::cout << "Found Material Successfully: " << mat << "\n";
			quickstream.str("");
			quickstream.clear();
			break;
		}
		if(line[0] == 'f'){
			break;
		} else if(line[0] == 'v'){
			auto iss = std::istringstream {line.substr(1)};
			iss >> v1 >> v2 >> v3;

			//emplace_back for instantiating new objects
			vertices.emplace_back( Vec3(v1, v2, v3) );
		} else {
			continue;
		}
	}

	//do while because line already contains the first 'f' line
	do {
		if(line[0] == 'o'){
			break;
		}
		if(line[0] == 'u'){
			std::cout << "Loading Material ... \n";
			std::stringstream quickstream{line};
			std::string mat;
			quickstream >> mat; //usemtl
			quickstream >> mat; //material name
			std::cout << "Trying to find material: " << mat  << "\n";
			current_material = material_map.find(mat)->second;
			std::cout << "Found Material Successfully: " << mat << "\n";
			quickstream.str("");
			quickstream.clear();
			break;
		}
		if(line[0] != 'f'){
			continue;
		}
		
		//need to dynamically figure out how many vertices are in a face
		std::vector<Vec3> face_vertices;

		if(!line.size())
			break;

		//create a string stream starting after the 'f' in the current line
		auto iss = std::istringstream {line.substr(1)};
		int v_index;

		while(iss >> v_index){
			face_vertices.push_back( vertices[v_index - 1] );
		}

		//std::vector elements
		Face* f = (Face*)malloc(sizeof(Face));

		f->vertices = (Vec3*)malloc(sizeof(Vec3) * face_vertices.size());
		memcpy(f->vertices, face_vertices.data(), sizeof(Vec3) * face_vertices.size());

		f->num_vertices = face_vertices.size();

		f->material = current_material;

		faces.push_back(*f);

		//reset string stream
		iss.str("");
		iss.clear();
		number_of_faces_in_object++;

	} while(std::getline(input_file, line));


	//allocate an object
	Object* obj = (Object*)malloc(sizeof(Object));
	
	ssize_t object_size = sizeof(Face) * number_of_faces_in_object;
	//allocate
	obj->faces = (Face*)malloc(object_size);
	memcpy(obj->faces, faces.data(), object_size);
	
	number_of_objects_in_scene++;

	obj->num_faces = number_of_faces_in_object;
	
	return obj;

}

Scene* construct_scene(std::ifstream& input_file){

	while(input_file.peek() != EOF){
		scene_objects.push_back(*parse_object(input_file));
	}

	Scene* s = (Scene*)malloc(sizeof(Scene));

	s->objects = (Object*)malloc(sizeof(Object) * number_of_objects_in_scene);

	memcpy(s->objects, scene_objects.data(), sizeof(Object) * number_of_objects_in_scene);

	s->num_objects = number_of_objects_in_scene;

	return s;
}

void init_materials(std::ifstream& mtl_file){
	std::string line;
	std::string mat_name;
	std::string cur;
	auto r = 0.0f, g = 0.0f, b = 0.0f;
	while(std::getline(mtl_file, line)){
		std::stringstream iss(line);
		while(iss >> cur){
			if(cur == "newmtl"){
				iss >> cur;
				mat_name = cur;
			}
			if(cur == "Kd"){
				iss >> r;
				iss >> g;
				iss >> b;
				if(!mat_name.size()){
					std::cout << "Error in material file: RGB values reached with no material name\n";
					exit(1);
				}
				//255 = alpha, just making it 100% opacity
				material_map.emplace(mat_name, Color{
						static_cast<unsigned char>(r * 255),
						static_cast<unsigned char>(g * 255),
						static_cast<unsigned char>(b * 255),
						255
						});
				std::cout << "Created new material: " << mat_name << "\n";
			}
		}
	}
}

Scene* load_file(char* filename){ 
	//instantiates a full std::string object, not just a pointer
	std::string input_filename_string = filename;
	vertices.clear();
	number_of_faces_in_object = 0;
	number_of_objects_in_scene = 0;

	
	//attempt to load material files first

	std::string mtl_file_name = filename;
	mtl_file_name.replace(mtl_file_name.rfind('.'), std::string::npos, ".mtl");

	std::ifstream materials_file(mtl_file_name);
	
	if(materials_file.is_open()){
		init_materials(materials_file);
	}
	else {
		std::printf("No Materials File Found\n");
	}

	std::ifstream input_file(input_filename_string, std::ios::in);

	if(input_file.is_open()){
		std::printf("Successfully Opened .obj file, parsing...\n");

		Scene* scene = construct_scene(input_file);
		
		input_file.close();

		return scene;
	}

	else {
		std::printf("Error opening .obj file, exiting... \n");
		exit(1);
	}

	return NULL;
}
