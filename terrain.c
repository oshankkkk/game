#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "model.h"

enum Align {

	CENTER,
	LEFT,
	RIGHT,
	TOP,
	BUTTOM,
	TOP_LEFT_CORNER,
	TOP_RIGHT_CORNER,
	BUTTOM_LEFT_CORNER,
	BUTTOM_RIGHT_CORNER

};

void smooth(int grid[GRIDROW][GRIDCOL],int temp[GRIDROW][GRIDCOL],enum Align alignment){
	
	int count=0;
	for(int i=0;i<GRIDROW;i++){
		for(int j=0;j<GRIDCOL;j++){

			switch (alignment) {
				case CENTER:
					if (i==0||j==0||i==GRIDROW-1||j==GRIDCOL-1){
						temp[i][j]=0;      
					continue;	
					}
						break;
				case 	LEFT:
					if (i==0){
						temp[i][j]=1;      
					continue;	
					}
						break;
				case 	RIGHT:
					if (i==GRIDROW-1){
						temp[i][j]=1;      
					continue;	
					}
						break;
				case 	TOP:
					if (j==0){
						temp[i][j]=1;      
					continue;	
					}
						break;
				case 	BUTTOM:
					if (j==GRIDCOL-1){
						temp[i][j]=1;      
					continue;	
					}
						break;
				case 	TOP_LEFT_CORNER:
					if (j==0||i==0){
						temp[i][j]=1;      
					continue;	
					}
						break;
				case 	TOP_RIGHT_CORNER:
					if (j==0||i==GRIDROW-1){
						temp[i][j]=1;      
					continue;	
					}
						break;
				case 	BUTTOM_LEFT_CORNER:
					if (i==0||j==GRIDCOL-1){
						temp[i][j]=1;      
					continue;	
					}
					break;
				case 	BUTTOM_RIGHT_CORNER:
					if (j==GRIDCOL-1||i==GRIDROW-1){
						temp[i][j]=1;      
					continue;	
					}
					break;

				

			}		
				for (int di = -1; di <= 1; di++) {
						for (int dj = -1; dj <= 1; dj++) {

							if (di == 0 && dj == 0)
								continue;;

							if (grid[i + di][j + dj] == 1)
								count++;
						}
					}

					temp[i][j] = (count >= 5) ? 1 : 0; 
					count=0;

		}
	}
};

int genmap(int grid[GRIDROW][GRIDCOL],size_t gridsize){

	srand(time(NULL));

	int count=0;

	int temp[GRIDROW][GRIDCOL]={0};

	for(int i=0;i<GRIDROW;i++){
		for(int j=0;j<GRIDCOL;j++){
		//if (i == 0 || j == 0 || i == GRIDROW - 1 || j == GRIDCOL- 1) {
		//	grid[i][j]=0;
		//}else{
			grid[i][j] = (rand() % 100 < 55) ? 1:0;
		//}
		}
	}

	for(int a=0;a<SAMPLECOUNT;a++){
		smooth(grid,temp,RIGHT);
		memcpy(grid,temp, gridsize);
	}

	return 0;
}

int printmap(int grid[GRIDROW][GRIDCOL]){
	for (int y = 0; y < GRIDROW; y++) {
		for (int x = 0; x < GRIDCOL; x++) {
			putchar(grid[y][x] == 1? '#' : ' ');
		}
		putchar('\n');
	}
	putchar('\n');
	return 0;
}

