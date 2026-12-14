#include "raylib.h"
#include "../include/model.h"

void water(Partical **grid){
	int moved=0;

	for (int j = GRIDCOL - 1; j >= 0; j--){

		for (int i = 0; i < GRIDROW; i++){

			if (grid[i][j].type==NONE || grid[i][j].type!=WATER){
				continue;
			}	

			Partical g = grid[i][j];

			g.velocity.y += g.acc.y;

			g.accum += g.velocity.y;
			int steps = (int)g.accum;

			g.accum -= steps;

			int x = i, y = j;

			while (steps > 0){

				steps--;

				if (y + 1 >= GRIDCOL) { 
					g.velocity.y = 0; 
					g.accum = 0;
					break; 
				}
				if (!grid[x][y+1].type) {
					//bottom block vacent
					y++;
					moved=1;
				}else{
					//spread away
					if(x==0){
						if (!grid[x+1][y+1].type) {
							x ++;
							y++;
							moved=1;
						}else if(!grid[x+1][y+1].type){
							x ++;
							moved=1;
						}
					}else if (x==GRIDROW-1){
						if (!grid[x-1][y+1].type) {
							x --; 
							y++;
							moved=1;
						}else if(!grid[x-1][y].type){
							x --;
							moved=1;
						}	
					}else{
						int dir = GetRandomValue(0, 1) ? 1 : 0;
						if(dir){
							if (!grid[x-1][y+1].type) {
								x --; 
								y++;
								moved=1;
							}else if (!grid[x-1][y].type) {
								x --;
								moved=1;
							}
						}else{
							if (!grid[x+1][y+1].type) {
								x ++; 
								y++;
								moved=1;
							}else if (!grid[x+1][y].type) {
								x ++;
								moved=1;
							}			
						}
					}
				}

				if(!moved){
					g.velocity.y = 0; 
					g.accum = 0;
					moved=0;
					break;

				}

				if (y == GRIDCOL - 1) { 
					g.velocity.y = 0; 
					g.accum = 0; 
				}
			}

			grid[i][j] = (Partical){0};  
			grid[x][y] = g;  

		}
	}
}


//	Vector2 mouspoistion;

//	mouspoistion=GetMousePosition();
//	if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
//		int r = mouspoistion.x / CELLSIZE;
//		int c = mouspoistion.y / CELLSIZE;

//		if (r >= 0 && r < GRIDROW && c >= 0 && c < GRIDCOL && !grid[r][c].filled ) {
//			grid[r][c] = (Grain){.velocity={0,0},.acc={0,GRAVITY},.filled=1,.mass=10,.accum=0};
//		}
//	}

