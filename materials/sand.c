#include "raylib.h"
#include "../include/model.h"

void sand(Partical**grid){

	for (int j = GRIDCOL - 1; j >= 0; j--){
		for (int i = 0; i < GRIDROW; i++){

			//if the current block is none

			if (grid[i][j].type==NONE || grid[i][j].type!=SAND){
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

				int dir = GetRandomValue(0, 1) ? 1 : -1;

				if (!grid[x][y+1].type) {
					y++;
				} else if (x+dir >= 0 && x+dir < GRIDROW && !grid[x+dir][y+1].type) {
					x += dir; y++;
				} else if (x-dir >= 0 && x-dir < GRIDROW && !grid[x-dir][y+1].type) {
					x -= dir; y++;
				} else {
					g.velocity.y = 0; 
					g.accum = 0;
					break;
				}
			}

			if (y == GRIDCOL - 1) { g.velocity.y = 0; g.accum = 0; }
			grid[i][j] = (Partical){0};  
			grid[x][y] = g;  

		}
	}
}

