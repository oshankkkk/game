//#include "raylib.h"
//#include <stdlib.h>
//#include "../include/model.h"
//#include "../src/terrain.c"
//
//int main(void){
//
//	while (!WindowShouldClose()){
//
//		Vector2 mouspoistion=GetMousePosition();
//
//		if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
//			int r = mouspoistion.x / CELLSIZE;
//			int c = mouspoistion.y / CELLSIZE;
//
//			if (r >= 0 && r < GRIDROW && c >= 0 && c < GRIDCOL && !grid[r][c].filled ) {
//				grid[r][c] = (Grain){.velocity={0,0},.acc={0,GRAVITY},.filled=1,.mass=10,.accum=0};
//			}
//		}
//
//		BeginDrawing();
//
//		ClearBackground(BLACK);
//
//		for (int i=0;i<GRIDROW;i++){
//			for (int j=0;j<GRIDCOL;j++){
//				if(grid[i][j].filled==1){
//					DrawRectangle(i*CELLSIZE,j*CELLSIZE,CELLSIZE,CELLSIZE,GRAY);
//				}
//			}
//		}
//
//		EndDrawing();
//	}
//
//	CloseWindow();        
//
//	return 0;
//}
//
//int setupterrian(){
//float **grid=calloc(GRIDROW, sizeof(*grid));
//
//	for (int i=0;i<GRIDROW;i++){
//		grid[i]=calloc(GRIDCOL,sizeof(**grid));
//		if (grid[i] == NULL) {
//			for (int j = 0; j < i; j++) {
//				free(grid[j]);
//			}
//			free(grid);
//			return 1;
//		}
//	}
//
//	InitWindow(SCREEN_WIDTH,SCREEN_HEIGHT,"rock");
//
//	SetTargetFPS(60);
//
//	while (!WindowShouldClose()) {
//
//		BeginDrawing();
//
//		ClearBackground(RAYWHITE);
//
//		for (int i=0;i<GRIDROW;i++){
//			for (int j=0;j<GRIDCOL;j++){
//
//			}
//		}
//
//		EndDrawing();
//	}
//
//	CloseWindow(); 
//
//	for (int x = 0; x < GRIDROW; x++) free(grid[x]);
//	free(grid);
//
//	return 0;
//
//}
