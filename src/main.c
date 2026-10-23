#define SDL_MAIN_HANDLED
#include "SDL3/SDL.h"
#include "math.h"
#include "stdbool.h"
#include "stdint.h"

#define WIDTH 800
#define HEIGHT 400

bool keys[512];

SDL_Window *win;
SDL_Renderer *ren;

#define MAP_WIDTH 16
#define MAP_HEIGHT 16

typedef uint8_t byte;
typedef long fixed;

int map[MAP_HEIGHT][MAP_WIDTH] = {
	{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
	{1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
	{1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
	{1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
	{1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
	{1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
	{1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
	{1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
	{1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
	{1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
	{1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
	{1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
	{1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
	{1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
	{1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,1},
	{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
};

typedef struct {
	float x, y, angle, mag;
} ray;

typedef struct {
	float xpos, ypos, angle;
} actor_t;

typedef enum {
	east,
	northeast,
	north,
	northwest,
	west,
	southwest,
	south,
	southeast,
	nodir
} dirtype;


typedef struct objstruct {
	int ticcount;
	// statetype state;
	byte flags;

	long distance;
	dirtype dir;
	fixed x,y;

	unsigned tile_x,tile_y;	
	byte area_number;
	int view_x;
	unsigned view_height;

	fixed transx,transy;

	int angle;
	int hitpoints;
	long speed;

	struct objstruct *next,*prev;	// objects all exist as members of linked list	
} objtype;

actor_t player = { 3.0f, 3.0f, 0.0f };

void renderScene() {
	SDL_SetRenderDrawColor(ren, 0, 100, 0, 122);
	SDL_RenderClear(ren);

	ray r;
	for (int x = 0; x < WIDTH; x++) {
		r.angle = (player.angle - 0.5f) +
		( (float) x / WIDTH);
		r.x = cos(r.angle);
		r.y = sin(r.angle);

		r.mag = 0.0f;
		// calculate distance between player and map based on
		// ray
		while (1) {
			int testX = (int)(player.xpos + r.x * r.mag);
			int testY = (int)(player.ypos + r.y * r.mag);

			if (testX < 0 || testY < 0 || testX >= MAP_WIDTH
				|| testY >= MAP_HEIGHT) break;
			if (map[testY][testX] == 1) break;

			r.mag += 0.01f;
		}

		int wallHeight = (int)(HEIGHT / r.mag + 0.0001f);
		SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);

		// draws white walls vertically line by line (notice how
		// x is the same for both args)
		// calulated from player's position
		SDL_RenderLine(ren, x, HEIGHT/2 - wallHeight/2, x,
			HEIGHT/2 + wallHeight/2);
	}

	SDL_RenderPresent(ren);
}	

void handleInput() {
	const float speed = 0.05f;

	// moves forward and backward respectively
	if (keys[SDL_SCANCODE_W]) {
		player.xpos += cos(player.angle) * speed;
		player.ypos += sin(player.angle) * speed;
	}
	if (keys[SDL_SCANCODE_S]) {
		player.xpos -= cos(player.angle) * speed;
		player.ypos -= sin(player.angle) * speed;
	}

	// doesn't move, just turns head left and right
	if (keys[SDL_SCANCODE_A]) player.angle -= 0.05f;

	if (keys[SDL_SCANCODE_D]) player.angle += 0.05f;
}


int main()
{
	SDL_Init(SDL_INIT_VIDEO);

	win = SDL_CreateWindow("PowderKeg", WIDTH, HEIGHT, 0);
	ren = SDL_CreateRenderer(win, NULL);

	bool running = true;

	while (running) {
		SDL_Event e;

		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_EVENT_QUIT)
				running = false;
			if (e.type == SDL_EVENT_KEY_DOWN)
				keys[e.key.scancode] = true;
			if (e.type == SDL_EVENT_KEY_UP)
				keys[e.key.scancode] = false;
		}

		handleInput();
		renderScene();
		SDL_Delay(16);
	}

	SDL_DestroyRenderer(ren);
	SDL_DestroyWindow(win);
	SDL_Quit();
	return 0;
}
