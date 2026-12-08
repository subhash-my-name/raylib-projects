#include "target.h"
#include <cmath>
#include <random>
#include <raylib.h>

constexpr int redHp = 5, redRad = 15;
constexpr int brownHp = 7, brownRad = 20;
constexpr int blackHp = 10, blackRad = 25;

std::random_device rd;
std::mt19937 gen(rd());

std::uniform_real_distribution<> vel(-10, 8);

Target::Target(int hp, int rad) : health{hp}, radius{rad} {}

Red::Red() : Target(redHp, redRad) {
	velocity.x = 18;
	velocity.y = 18;
}

void Red::setPos(){
	std::uniform_real_distribution<> distrX(radius + 1, screenWidth - radius - 1);
	std::uniform_real_distribution<> distrY(radius + 1, screenHeight - radius - 1);
	pos.x = distrX(gen);
	pos.y = distrY(gen);
//	std::cout << "RED: " << '\n';
//	std::cout << pos.x << '\n';
//	std::cout << pos.y << '\n';
}

void Red::move_special(){
	Vector2 mousePos = {0, 0};
	if(static_cast<int>(GetTime()) % 1 == 0)
		mousePos = GetMousePosition();
	auto crosshairRedDist = sqrt(std::pow(mousePos.x - pos.x, 2) + std::pow(mousePos.y - pos.y, 2));
	if(crosshairRedDist > 2 * radius)
		return;

	static int setPosOnce = 0;
	if(setPosOnce == 0){
		setPos();
		setPosOnce++;
	}
	constexpr int vel_update_time = 2; // in seconds
	int i = 80;
	if(static_cast<int>(GetTime()) % vel_update_time == 0){
		velocity.x = vel(gen) + i * std::sin(velocity.x);
		velocity.y = vel(gen) - i * std::sin(velocity.y);
		i *= -1;
	}

	pos.x += GetFrameTime() * velocity.x * 9.3;
	pos.y += GetFrameTime() * velocity.y * 9.3;
}

void Red::move(){
	if(specialAbility){
		move_special();
		return;
	}

	constexpr int vel_update_time = 2; // in seconds
	int i = 40;
	if(static_cast<int>(GetTime()) % vel_update_time == 0){
		velocity.x = vel(gen) + i * std::sin(velocity.x);
		velocity.y = vel(gen) - i * std::sin(velocity.y);
		i *= -1;
	}

	pos.x += GetFrameTime() * velocity.x * 9.3;
	pos.y += GetFrameTime() * velocity.y * 9.3;
}

Brown::Brown() : Target(brownHp, brownRad) {}

void Brown::setPos(){
	std::uniform_real_distribution<> distrX(radius + 1, screenWidth - radius - 1);
	std::uniform_real_distribution<> distrY(radius + 1, screenHeight - radius - 1);
	pos.x = distrX(gen);
	pos.y = distrY(gen);
//	std::cout << "BROWN: " << '\n';
//	std::cout << pos.x << '\n';
//	std::cout << pos.y << '\n';
}
Black::Black() : Target(blackHp, blackRad) {}

void Brown::move(){
	constexpr int vel_update_time = 3; // in seconds
	int i = 30;
	if(static_cast<int>(GetTime()) % vel_update_time == 0){
		velocity.x = vel(gen) + i * std::tan(velocity.x);
		velocity.y = vel(gen) - i * std::tan(velocity.y);
		i *= -1;
	}

	pos.x += GetFrameTime() * velocity.x * 3.3;
	pos.y += GetFrameTime() * velocity.y * 3.3;
}

void Black::move_special(){
	std::uniform_int_distribution<> probability(0, 10);
	Vector2 mousePos = {0, 0};
	if(static_cast<int>(GetTime()) % 1 == 0)
		mousePos = GetMousePosition();
	auto crosshairBlackDist = sqrt(std::pow(mousePos.x - pos.x, 2) + std::pow(mousePos.y - pos.y, 2));
	if(crosshairBlackDist > 2 * radius)
		return;

	int chance = probability(gen);
	static int crosshairCollisionCount = 0;
	if(chance == 1){
		crosshairCollisionCount++;
		return;
	}
	if(crosshairCollisionCount == 0){
		setPos();
	}
}

void Black::move(){
	if(specialAbility){
		move_special();
		return;
	}
	constexpr int vel_update_time = 4; // in seconds
	int i = 50;
	if(static_cast<int>(GetTime()) % vel_update_time == 0){
		velocity.x = 1.5 * vel(gen) + i * std::cos(velocity.x) * std::cos(velocity.y);
		velocity.y = 1.2 * vel(gen) - i * std::cos(velocity.y) * std::cos(velocity.x);
		i *= -1;
	}

	pos.x += GetFrameTime() * velocity.x * 4.3;
	pos.y += GetFrameTime() * velocity.y * 4.3;
}

void Black::setPos(){
	std::uniform_real_distribution<> distrX(radius + 1, screenWidth - radius - 1);
	std::uniform_real_distribution<> distrY(radius + 1, screenHeight - radius - 1);
	pos.x = distrX(gen);
	pos.y = distrY(gen);
//	std::cout << "BLACK: " << '\n';
//	std::cout << pos.x << '\n';
//	std::cout << pos.y << '\n';
}

