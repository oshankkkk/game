#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define SCREENW 1200
#define SCREENH 800
#define SAMPLECOUNT 3

#define CELLSIZE 8
#define GRIDROW SCREENW/CELLSIZE
#define GRIDCOL SCREENH/CELLSIZE

void smooth(int grid[GRIDROW][GRIDCOL],int grid2[GRIDROW][GRIDCOL]){

	int count=0;
	for(int i=0;i<GRIDROW;i++){
		for(int j=0;j<GRIDCOL;j++){

			if (i==0||j==0||i==GRIDROW-1||j==GRIDCOL-1){
				count++;
				continue;
			}
			for (int di = -1; di <= 1; di++) {
				for (int dj = -1; dj <= 1; dj++) {

					if (di == 0 && dj == 0)
						continue;

					if (grid[i + di][j + dj] == 1)
						count++;

				}
			}

			if(count>=4){
				grid2[i][j]=1;
			}
			count=0;
		}
	}

};


int main(void){

	int count=0;
	int grid[GRIDROW][GRIDCOL]={0};
	int grid2[GRIDROW][GRIDCOL]={0};

	for(int i=0;i<GRIDROW;i++){
		for(int j=0;j<GRIDCOL;j++){
			grid[i][j] = (rand() % 100 < 40 ) ? 1:0;
		}
	}

	for(int a=0;a<SAMPLECOUNT;a++){
		smooth(grid, grid2);
		memcpy(grid2, grid, sizeof(grid));
	}

    for (int y = 0; y < GRIDROW; y++) {
        for (int x = 0; x < GRIDCOL; x++) {
            putchar(grid2[y][x] == 1? '#' : ' ');
        }
        putchar('\n');
    }
    putchar('\n');

	return 0;
}
















