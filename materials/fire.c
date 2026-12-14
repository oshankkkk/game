#include "raylib.h"
#include "../include/model.h"
#include <stdlib.h>

void fire(){
//make fire simulation
}

int main(void){

	InitWindow(SCREEN_WIDTH,SCREEN_HEIGHT, "sand");

	SetTargetFPS(60);               

	Grain **grid=calloc(GRIDROW, sizeof(*grid));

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

		mouspoistion=GetMousePosition();

		if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
			int r = mouspoistion.x / CELLSIZE;
			int c = mouspoistion.y / CELLSIZE;

			if (r >= 0 && r < GRIDROW && c >= 0 && c < GRIDCOL && !grid[r][c].filled ) {
				grid[r][c] = (Grain){.velocity={0,0},.acc={0,GRAVITY},.filled=1,.mass=10,.accum=0};
			}
		}

		BeginDrawing();

		ClearBackground(BLACK);

		for (int i=0;i<GRIDROW;i++){
			for (int j=0;j<GRIDCOL;j++){
				if(grid[i][j].filled==1){
					DrawRectangle(i*CELLSIZE,j*CELLSIZE,CELLSIZE,CELLSIZE,RED);
				}
			}
		}

		EndDrawing();
	}

	CloseWindow();        

	return 0;
}

