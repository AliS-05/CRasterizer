//a face is simply a collection of vertices

typedef struct {
	int x;
	int y;
} Point;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3* vertices;
    int num_vertices;
} Face;

typedef struct {
    Face* faces;
    int num_faces;
} Object;

Object* load_obj(char* filename);
