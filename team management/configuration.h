#pragma once
#include <iostream>
#include <string>


struct MAIN {
	std::string team;
	std::string coach;
	std::string season;
	std::string category;
	std::string sport;
};

extern MAIN team;

void configuration();