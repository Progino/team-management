#pragma once
#include <iostream>
#include <string>

using namespace std;

struct MAIN {
	string team;
	string coach;
	string season;
	string category;
	string sport;
};

extern MAIN team;

void configuration();

void saveConfiguration();

bool loadConfiguration();