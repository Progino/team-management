#pragma once
#include <iostream>
#include <string>

using namespace std;

struct PLAYER {
	string name;
	string surname;
	string birth;
	int number;
	string role;
	string status = "active";//active,injured,suspended
};

extern vector <PLAYER> player;

void roster();

void training();

void matches();

void analytics();

void share();

void settings();