#include <iostream>
#include <fstream>
#include <cstdio>
#include <sstream>
#include <vector>
#include <cstdio>
//for face and object structs

extern "C" {
#include "main.h"
}

std::vector<Vec3> vertices;
std::vector<Face> faces;
int number_of_faces_in_object;

Object* parse_vertices(std::ifstream& input_file){
	vertices.clear();
	faces.clear();
	number_of_faces_in_object = 0;

	std::string line;
	char line_type = 'x'; //ie vertice or face
	auto v1 = 0.0f, v2 = 0.0f, v3 = 0.0f;
	auto vertices_in_face = 0;

	while(std::getline(input_file, line)){
		
		//ignore comments
		if(line[0] == '#')
			continue;
		if(line[0] == 'f')
			break;

		auto iss = std::istringstream {line.substr(1)};
		iss >> v1 >> v2 >> v3;
		
		//emplace_back for instantiating new objects
		vertices.emplace_back( Vec3(v1, v2, v3) );
	}
	
	//do while because line already contains the first 'f' line
	do {
		//need to dynamically figure out how many vertices are in a face
		std::vector<Vec3> face_vertices;
		
		if(!line.size())
			break;
		

		//create a string stream starting after the 'f' in the current line
		auto iss = std::istringstream {line.substr(1)};
		int v_index;
		while(iss >> v_index){
			face_vertices.push_back( vertices[v_index - 1] );
			vertices_in_face++;
		}
		
		//std::vector elements
		Face* f = (Face*)malloc(sizeof(Face));

		f->vertices = (Vec3*)malloc(sizeof(Vec3) * vertices_in_face);
		memcpy(f->vertices, face_vertices.data(), sizeof(Vec3) * vertices_in_face);

		f->num_vertices = vertices_in_face;

		faces.push_back(*f);

		//faces.emplace_back( Face(std::move(&face_vertices), vertices_in_face) );

		//reset string stream
		iss.str("");
		iss.clear();
		number_of_faces_in_object++;

	} while(std::getline(input_file, line));
	
	
	//allocate an object
	Object* obj = (Object*)malloc(sizeof(Object));

	//allocate
	obj->faces = (Face*)malloc((sizeof(Face) * vertices_in_face) * number_of_faces_in_object);

	memcpy(obj->faces, faces.data(), (sizeof(Face) * vertices_in_face) * number_of_faces_in_object);

	obj->num_faces = number_of_faces_in_object;

	return obj;
}

Object* load_obj(char* filename){ 
	//instantiates a full std::string object, not just a pointer
	std::string input_filename_string = filename;
	
	std::ifstream input_file(input_filename_string, std::ios::in);
	
	if(input_file.is_open()){
		std::printf("Successfully Opened .obj file, parsing...\n");
		Object* parsed_obj = parse_vertices(input_file);
		return parsed_obj;
	} else {
		std::printf("Error opening .obj file, exiting... \n");
		exit(1);
	}
	return NULL;
}
