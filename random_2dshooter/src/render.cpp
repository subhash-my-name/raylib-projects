#include "target.h"
#include <random>
#include <raylib.h>
#include <concepts> // using C++ 20 for the first time!! :D
#include <string>
#include <cstring>


template<typename T1, typename T2>
	requires (std::same_as<T1, Red> || std::same_as<T1, Brown> || std::same_as<T1, Black>) &&
	(std::same_as<T2, Red> || std::same_as<T2, Brown> || std::same_as<T2, Black>)
inline bool target_check_intracollision(const T1& target1, const T2& target2){
	return CheckCollisionCircles(target1.getPos(), target1.getRad(), target2.getPos(), target2.getRad());
}

// maybe i can use template to not repeat this function 3 times
/* inline bool red_black_collision(const Red& red, const Black& black){
	return CheckCollisionCircles(red.getPos(), red.getRad(), black.getPos(), black.getRad());
}

inline bool red_brown_collision(const Red& red, const Brown& brown){
	return CheckCollisionCircles(red.getPos(), red.getRad(), brown.getPos(), brown.getRad());
}

inline bool brown_black_collision(const Brown& brown, const Black& black){
	return CheckCollisionCircles(brown.getPos(), brown.getRad(), black.getPos(), black.getRad());
} */

template<typename T>
	requires std::same_as<T, Red> || std::same_as<T, Brown> || std::same_as<T, Black>
inline bool target_cursor_check_hit(const T& target){
	return CheckCollisionPointCircle(GetMousePosition(), target.getPos(), target.getRad());
}


template<typename T>
	requires std::same_as<T, Red> || std::same_as<T, Brown> || std::same_as<T, Black>
bool checkBoundaryCollision(const T& target){
	constexpr static Rectangle boundary = {
		0.0f, 
		0.0f,
		screenWidth,
		screenHeight
	};

	return CheckCollisionCircleRec(target.getPos(), target.getRad(), boundary);
}

int main(){
	
	InitWindow(screenWidth, screenHeight, "wow, what a game! i hope it blows up.");
	InitAudioDevice();

	Texture2D texBackground = LoadTexture("textures/wall.png");
	SetTextureWrap(texBackground, TEXTURE_WRAP_REPEAT);
	SetTextureFilter(texBackground, TEXTURE_FILTER_BILINEAR);

	std::random_device rd2;
	std::mt19937 gen(rd2());
	std::uniform_int_distribution<> invisProbability(1, 12);
	static int invisVal = -1;

	SetMouseCursor(MOUSE_CURSOR_CROSSHAIR);

	constexpr double scaleBg = 0.62;

	SetTargetFPS(60);

	Red red_test;
	red_test.setPos();

	Brown brown_test;
	brown_test.setPos();

	Black black_test;
	black_test.setPos();

	bool victory = false;

	std::uniform_int_distribution<> probability2(0, 10);
	Sound shoot1 = LoadSound("sounds/gunshot1.wav");
	Sound dead = LoadSound("sounds/gunshot2.wav");

	while(!WindowShouldClose()){

		if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
			int soundChoice = probability2(gen);	
			if(target_cursor_check_hit(red_test) || target_cursor_check_hit(black_test) || target_cursor_check_hit(brown_test))
				PlaySound(shoot1);
			else
				PlaySound(dead);
		}
			

		float currentWidth = (float) GetScreenWidth();
		float currentHeight = (float) GetScreenHeight();

		Rectangle sourceRec = {
			0.0f,
			0.0f,
			currentWidth / static_cast<float>(scaleBg),
			currentHeight / static_cast<float>(scaleBg)
		};
		
		Rectangle destRec = {
			0.0f,
			0.0f,
			currentWidth,
			currentHeight
		};

		// okay... this is the normal move function. 
		// normal as in, linear. nothign special.
		// the plan is to make it such that the motion changes
		// every 2 seconds or so.
		red_test.move();
		brown_test.move();
		black_test.move();

		if(!checkBoundaryCollision(red_test))
			red_test.setPos();

		if(!checkBoundaryCollision(brown_test))
			brown_test.setPos();

		if(!checkBoundaryCollision(black_test))
			black_test.setPos();


		if(target_cursor_check_hit(red_test) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
			red_test.reduceHealth();
			std::cout << red_test.getHealth() << std::endl;
		}

		if(target_cursor_check_hit(brown_test) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
			brown_test.reduceHealth();
			std::cout << brown_test.getHealth() << std::endl;
		}

		if(target_cursor_check_hit(black_test) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
			black_test.reduceHealth();
			std::cout << black_test.getHealth() << std::endl;
		}

		static int timeElapsed = 0;
		if(!victory)
			timeElapsed = static_cast<int>(GetTime());
		std::string timeText = std::to_string(timeElapsed);
		char timeChar[timeText.length() + 1];
		std::strcpy(timeChar, timeText.c_str());

		BeginDrawing();

		ClearBackground(GRAY);
//		DrawTexture(texBackground, 0, 0, WHITE);

//		DrawTexturePro(texBackground, sourceRec, destRec, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);

		constexpr int redSpecialPowerHealth = 1;
		bool drawRed = true;
		if(red_test.getHealth() == 0)
			drawRed = false;

		if(red_test.getHealth() == redSpecialPowerHealth)
			red_test.specialAbility = true;
		if(drawRed)
			DrawCircleV(red_test.getPos(), red_test.getRad(), RED);	

		bool drawBrown = true;
		if(brown_test.getHealth() == 0)
			drawBrown = false;
		// not really a problem if collision happens and drawing fails
		// cause then it'll simply try again in the next frame. 
		// we are doign 60 frames per second... the player won't even notice
		// that the drawing did not occur in the first frame until they're recording
		// at 60fps. ALL I AM SAYING IS, THIS IS FINE.
		// and yes, i want them to go invisible upon collision. like a superpower.
		if(drawBrown && !target_check_intracollision(red_test, brown_test)) {
			constexpr int invisHealth = 2;
			if(brown_test.getHealth() != invisHealth)
				DrawCircleV(brown_test.getPos(), brown_test.getRad(), BROWN);

			else if(static_cast<int>(GetTime()) % 2 == 0)
				invisVal = invisProbability(gen);

			// so out of the 10 possible values, if invisVal takes any value
			// that is divisble by 2, then it has the probability of being
			// invisible appromixately half. kind of Brown's special ability.
			if(static_cast<int>(invisVal) % 4 == 0)
				DrawCircleV(brown_test.getPos(), brown_test.getRad(), BROWN);
		}

		bool drawBlack = true;
		constexpr int blackSpecialPowerHealth = 1;
		if(black_test.getHealth() == 0)
			drawBlack = false;

		if(black_test.getHealth() == blackSpecialPowerHealth)
			black_test.specialAbility = true;

		if(drawBlack && !target_check_intracollision(red_test, black_test))
			DrawCircleV(black_test.getPos(), black_test.getRad(), BLACK);

		if(red_test.getHealth() + brown_test.getHealth() + black_test.getHealth() == 0){
			constexpr int victory_text_size = 60;
			DrawText("VICTORY!", static_cast<double>(screenWidth) / 2 - 2.9 * victory_text_size, screenHeight / 2, victory_text_size, GREEN);
			victory = true;
		}

		DrawText(timeChar, 10, 10, 40, GREEN);
		EndDrawing();
	}
}
