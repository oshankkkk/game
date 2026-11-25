#define FNL_IMPL
#include "include/FastNoiseLite.h"
#include <stdlib.h>
#include <time.h>
#include "raylib.h"

#define CELLSIZE 8
#define SCREENW 1200
#define SCREENH 850
#define GRIDROW SCREENW/CELLSIZE
#define GRIDCOL SCREENH/CELLSIZE
#define GRAVITY .25f

static Color NoiseToColor(float v)
{
	float t = (v + 1.0f) / 2.0f;          // map -1..1 to 0..1
	if (t < 0.0f) t = 0.0f;
	if (t > 1.0f) t = 1.0f;

	if (t < 0.35f) return BLUE;            // water
	if (t < 0.45f) return PINK;           // sand
	if (t < 0.70f) return ORANGE;       // grass
	if (t < 0.85f) return BLACK;            // rock
	return YELLOW;                       // snow
}

int main(void){

	const int screenWidth = 800;
	const int screenHeight = 450;


	int min = 1, max = 100;
    int ranged_num = (rand() % (max - min + 1)) + min;

	fnl_state noisestate=fnlCreateState();

	noisestate.seed = ranged_num;

	noisestate.noise_type = FNL_NOISE_OPENSIMPLEX2;

	float **grid=calloc(GRIDROW, sizeof(*grid));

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

	int i = 0;
	for (int y = 0; y < GRIDROW; y++)
	{
		for (int x = 0; x < GRIDCOL; x++)
		{
			grid[y][x] = fnlGetNoise2D(&noisestate, x, y);
		}
	}

	InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

	SetTargetFPS(60);

	while (!WindowShouldClose()) {

		BeginDrawing();

		ClearBackground(RAYWHITE);

		for (int i=0;i<GRIDROW;i++){
			for (int j=0;j<GRIDCOL;j++){



				DrawRectangle(i * CELLSIZE, j * CELLSIZE,
						CELLSIZE, CELLSIZE,
						NoiseToColor(grid[i][j]));
			}
		}

		EndDrawing();

	}

	CloseWindow(); 

	for (int x = 0; x < GRIDROW; x++) free(grid[x]);
	free(grid);

	return 0;
}

