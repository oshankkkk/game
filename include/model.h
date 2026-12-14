#include "raylib.h"

#ifndef MODEL_H
#define MODEL_H

#define GRAVITY .25f
#define CELLSIZE 10
#define SAMPLECOUNT 4

#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 800

#define GRIDROW SCREEN_WIDTH/CELLSIZE
#define GRIDCOL SCREEN_HEIGHT/CELLSIZE

#define PIXELS_PER_METER 100 
#define WORLD_SIZE 3

//#define GRAVITY (9.8f * PIXELS_PER_METER)
#define JUMP_VELOCITY (4.4f * PIXELS_PER_METER)
#define PLAYER_SPEED (5.f * PIXELS_PER_METER)

#define PWIDTH 40.0f
#define PHEIGHT 40.0f

#define WORLD_WIDTH (SCREEN_WIDTH * WORLD_SIZE)
#define WORLD_HEIGHT (SCREEN_HEIGHT * WORLD_SIZE)

typedef struct{
	Vector2 position;
	Vector2 velocity;
	Vector2 acc;
	float mass;
}Player;

typedef struct{
	Vector2 velocity; 	
	Vector2 position;
}Floor;

enum Partical_Type{
	NONE=0,
	WATER,
	SAND,
};

typedef struct{
	Vector2 velocity;
	Vector2 acc;
	int mass;
	enum Partical_Type type;
	float accum;
}Partical;

enum Align {
	TOP_LEFT_CORNER,
	TOP,
	TOP_RIGHT_CORNER,
	RIGHT,
	BUTTOM_RIGHT_CORNER,
	BUTTOM,
	BUTTOM_LEFT_CORNER,
	LEFT,
	CENTER,
};

#endif
