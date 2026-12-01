#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "model.h"

void smooth(int grid[GRIDROW][GRIDCOL],int temp[GRIDROW][GRIDCOL]){
	for(int i=0;i<GRIDROW;i++){
		for(int j=0;j<GRIDCOL;j++){

			if (i==0||j==0||i==GRIDROW-1||j==GRIDCOL-1){
				temp[i][j]=1;      
				continue;
			}

			int count=0;
			for (int di = -1; di <= 1; di++) {
				for (int dj = -1; dj <= 1; dj++) {

					if (di == 0 && dj == 0)
						continue;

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

	int count=0;

	int temp[GRIDROW][GRIDCOL]={0};

	for(int i=0;i<GRIDROW;i++){
		for(int j=0;j<GRIDCOL;j++){
			if (i == 0 || j == 0 || i == GRIDROW - 1 || j == GRIDCOL- 1) {
				temp[i][j] =1;
			}else{
				grid[i][j] = (rand() % 100 < 55) ? 1:0;
			}
		}
	}

	for(int a=0;a<SAMPLECOUNT;a++){
		smooth(grid,temp);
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

