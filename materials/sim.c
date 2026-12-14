#include "raylib.h"
#include "../include/model.h"
#include "./sand.c"
#include "./water.c"
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int main(void){

	InitWindow(SCREEN_WIDTH,SCREEN_HEIGHT, "sim");

	enum Partical_Type partical_type=NONE;

	SetTargetFPS(60);               

	Partical **grid=calloc(GRIDROW, sizeof(*grid));

	for (int i=0;i<GRIDROW;i++){
		grid[i]=calloc(GRIDCOL,sizeof(**grid));
		if (grid[i] == NULL) {
			for (int j = 0; j < i; j++) {
				free(grid[j]);
			}
			free(grid);
			return 1;
		}
	}

	Vector2 mouspoistion;

	while (!WindowShouldClose()){

		if (IsKeyPressed(KEY_W)){
			partical_type=WATER;
		}else if(IsKeyPressed(KEY_S)){
			partical_type=SAND;
		}

		mouspoistion=GetMousePosition();

		if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {

			int r = mouspoistion.x / CELLSIZE;
			int c = mouspoistion.y / CELLSIZE;

			if (r >= 0 && r < GRIDROW && c >= 0 && c < GRIDCOL && !grid[r][c].type ) {
				grid[r][c] = (Partical){.velocity={0,0},.acc={0,GRAVITY},.type=partical_type,.mass=10,.accum=0};
			}
		}

		switch(partical_type){
			case SAND:
				sand(grid);
				break;
			case WATER:
				water(grid);
				break;
			case NONE:
				break;
		}

		BeginDrawing();

		ClearBackground(BLACK);

		for (int i=0;i<GRIDROW;i++){
			for (int j=0;j<GRIDCOL;j++){
				if(grid[i][j].type==SAND){
					DrawRectangle(i*CELLSIZE,j*CELLSIZE,CELLSIZE,CELLSIZE,BEIGE);
				}else if(grid[i][j].type==WATER){
					DrawRectangle(i*CELLSIZE,j*CELLSIZE,CELLSIZE,CELLSIZE,BLUE);
				}
			}
		}

		EndDrawing();
	}

	CloseWindow();        

	return 0;
}
