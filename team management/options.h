#pragma once
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct PLAYER {
	string name;
	string surname;
	string birth;
	int number;
	string role;
	string status = "active";
	int technique = 0;
	int physical = 0;
	int tactical = 0;
	int attitude = 0;
	int presence = 0;
};

struct WORKOUT {
	string name;
	int times;
};

struct TRAINING {
	int day;
	int month;
	string focus;
	vector <WORKOUT> workout;
};

extern vector <TRAINING> training;

extern vector <PLAYER> player;

void roster();

void train();

void matches();

void analytics();

void share();

void settings();