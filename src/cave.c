#include "raylib.h"
#include <stdlib.h>
//#include "model.h"
#include "./terrain.c"

int main(void){

	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "sand sim");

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

		int terrain[GRIDROW][GRIDCOL]={0};
		int err=genmap(terrain,sizeof(terrain));

		if (err){
			perror("gen map wrong");
		}

		for (int y = 0; y < GRIDROW; y++){
			for (int x = 0; x < GRIDCOL; x++){
			if(terrain[y][x]){
				grid[y][x] = (Grain){.velocity={0,0},.acc={0,GRAVITY},.filled=1,.mass=10,.accum=0};
			}
			}
		}


	while (!WindowShouldClose()){
		BeginDrawing();

		ClearBackground(BLACK);

		for (int i=0;i<GRIDROW;i++){
			for (int j=0;j<GRIDCOL;j++){
				if(grid[i][j].filled==1){
					DrawRectangle(i*CELLSIZE,j*CELLSIZE,CELLSIZE,CELLSIZE,GRAY);
				}
			}
		}

		EndDrawing();
	}

	CloseWindow();        

	return 0;
}

