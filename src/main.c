#include "raylib.h"
#include "raymath.h"
#include "../include/model.h"
#include "math.h"
#include "terrain.c"

int world[WORLD_SIZE][WORLD_SIZE][GRIDROW][GRIDCOL]={0}; 

void kinematics(Player *player,float dt){
	player->velocity.x+=player->acc.x*dt;
	player->velocity.y+=player->acc.y*dt;
}

// only when going down should stop
void collisioncheck(Player *player){

	int worldx=(int)floor((double)player->position.x/SCREEN_WIDTH);
	int worldy=(int)floor((double)player->position.y/SCREEN_HEIGHT);

    int px = ((int) player->position.x % SCREEN_WIDTH)/CELLSIZE;
    int pxl = ((int) (player->position.x +PWIDTH-1) % SCREEN_WIDTH)/CELLSIZE;

    int py = ((int) player->position.y % SCREEN_HEIGHT)/CELLSIZE;
    int pyl = ((int) (player->position.y +PHEIGHT-1) % SCREEN_HEIGHT)/CELLSIZE;

	for(int x=px;x<pxl;x++){
		for(int y=py;y<pyl;y++){
			if(world[worldx][worldy][x][y]==1){
				player->velocity.y=0;
				return;
			}
		}

	}

	player->acc.y=GRAVITY;

	//	if(player->position.y+PHEIGHT>=500){
	//		player->velocity.y=0;
	//	}else{
	//		player->acc.y=GRAVITY;
	//	}

}

enum Align alignment;

void initworldmap(){

	for (int i=0;i<WORLD_SIZE;i++){
		for (int j=0;j<WORLD_SIZE;j++){

			if(i==0 && j==0){
				alignment=TOP_LEFT_CORNER;
			}else if(i==WORLD_SIZE-1 && j==0){
				alignment=TOP_RIGHT_CORNER;
			}else if(i==WORLD_SIZE-1 && j==WORLD_SIZE-1){
				alignment=BUTTOM_RIGHT_CORNER;
			}else if(i==0 && j==WORLD_SIZE-1){
				alignment=BUTTOM_LEFT_CORNER;
			}else if(i==0){
				alignment=LEFT;
			}else if(i==WORLD_SIZE-1){
				alignment=RIGHT;
			}else if(j==WORLD_SIZE-1){
				alignment=BUTTOM;
			}else if(j==0){
				alignment=TOP;
			}else{
				alignment=CENTER;
			}

			int err=genmap(world[i][j],sizeof(world[i][j]),alignment);
			if (err){
				perror("gen map wrong");
				break;
			}
		}
	}
}

int main(void){

	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Game");

	SetTargetFPS(60);

	initworldmap();

	Player p1={
		.acc={0,0},
		.velocity={0,0},
		//this is what caused the y values to not start at 0, for the x, clamping is what makes it start at 0
		.position={40,100},
		//.position={40,500-PHEIGHT},
		.mass=80,
	};

	Floor floor={
		.velocity={0},
		.position={-5000,500},
	};

	Color playercol=RED;
	bool grounded=true;

	Camera2D cam={0};
	cam.offset=(Vector2){SCREEN_WIDTH/2.0f,SCREEN_HEIGHT/2.0f};

	cam.target=(Vector2){p1.position.x+PWIDTH/2,p1.position.y+PHEIGHT/2};

	cam.rotation=0.0f;
	cam.zoom=1.0f;

	float halfWidth = SCREEN_WIDTH/ (2.0f *cam.zoom);
	float halfHeight = SCREEN_HEIGHT/ (2.0f *cam.zoom);

	//	Grain **grid=calloc(GRIDROW, sizeof(*world[i]));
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

	//	for (int i=0;i<WORLD_SIZE;i++){
	//		for (int j=0;j<WORLD_SIZE;j++){
	//
	//			for (int y = 0; y < GRIDROW; y++){
	//				for (int x = 0; x < GRIDCOL; x++){
	//					if(world[i][j][y][x]){
	//					//	grid[y][x] = (Grain){.velocity={0,0},.acc={0,GRAVITY},.filled=1,.mass=10,.accum=0};
	//					}
	//				}
	//			}
	//		}
	//	}

	while (!WindowShouldClose()){

		float dt = GetFrameTime();

		kinematics(&p1,dt);

		collisioncheck(&p1);

		if (IsKeyDown(KEY_A)){
			p1.velocity.x=-PLAYER_SPEED;
		}else if (IsKeyReleased(KEY_A)){
			p1.velocity.x=0;
		}else if (IsKeyDown(KEY_D)){
			p1.velocity.x=PLAYER_SPEED;
		}else if (IsKeyReleased(KEY_D)){
			p1.velocity.x=0;
		} 

		if (IsKeyPressed(KEY_SPACE) && grounded){
			p1.velocity.y=-JUMP_VELOCITY;
		}

		//	if (IsKeyPressed(KEY_SPACE) ){
		//		p1.velocity.y=-JUMP_VELOCITY;
		//	}
		//	if (IsKeyPressed(KEY_F)){
		//		p1.velocity.y=+JUMP_VELOCITY;
		//	}

		p1.position.x+=p1.velocity.x*dt;
		p1.position.y+=p1.velocity.y*dt;

		Vector2 goal={p1.position.x+PWIDTH/2,p1.position.y+PHEIGHT/2};

		// smooth transition something, its optional so im commeting it for now
		//	float t=1.0f-expf(-8.0f*dt);    
		//	cam.target.x+=(goal.x-cam.target.x)*t;

		cam.target.x = p1.position.x + PWIDTH / 2.0f;
		cam.target.y = p1.position.y + PHEIGHT / 2.0f;

		float halfWidth = SCREEN_WIDTH / (2.0f * cam.zoom);
		float halfHeight = SCREEN_HEIGHT / (2.0f * cam.zoom);

		cam.target.x = Clamp(cam.target.x, halfWidth, WORLD_WIDTH - halfWidth);
		cam.target.y = Clamp(cam.target.y, halfHeight, WORLD_HEIGHT- halfHeight);		

		Rectangle prect={p1.position.x,p1.position.y,PWIDTH,PHEIGHT};

		BeginDrawing();

		ClearBackground(BLACK);

		BeginMode2D(cam);                       

		DrawRectangleRec(prect, playercol);

		for (int i=0;i<WORLD_SIZE;i++){
			for (int j=0;j<WORLD_SIZE;j++){
				for (int r=0;r<GRIDROW;r++){
					for (int c=0;c<GRIDCOL;c++){
						if(world[i][j][r][c]){
							DrawRectangle((i*GRIDROW+r)*CELLSIZE,(j*GRIDCOL+c)*CELLSIZE,CELLSIZE,CELLSIZE,GRAY);
						}
					}
				}
			}
		}

		//for (int i=0;i<GRIDROW;i++){
		//	for (int j=0;j<GRIDCOL;j++){
		//		if(grid[i][j].filled==1){
		//			DrawRectangle(i*CELLSIZE,j*CELLSIZE,CELLSIZE,CELLSIZE,GRAY);
		//		}
		//	}
		//}

		DrawRectangleRec((Rectangle){20,20,30,30},BLUE);

		EndMode2D();                            

		DrawText(TextFormat(" y velocity: %f",p1.velocity.y), 500, 10, 20,WHITE);
		DrawText(TextFormat("y acc: %f",p1.acc.y), 500, 45, 20,BLUE);

		EndDrawing();
	}
	CloseWindow();

	return 0;
}
