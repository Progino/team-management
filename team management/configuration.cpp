#include "configuration.h"
#include "system.h"
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>


using namespace std;

MAIN team;

const string con = "configuration.txt";

void saveConfiguration() {
	ofstream file(con);
	if (!file.is_open()) {
		return;
	}
	file << team.team << ";" << team.coach << ";" << team.season << ";" << team.category << ";" << team.sport << ";";

	file.close();
}

bool loadConfiguration() {
	ifstream file(con);
	if (!file.is_open()) {
		return false;
	}

	string line;
	if (!getline(file, line) || line.empty()) {
		file.close();
		return false;
	}
	else {
		stringstream ss(line);
		string t;
		string coach;
		string season;
		string category;
		string sport;
		getline(ss, t, ';');
		getline(ss, coach, ';');
		getline(ss, season, ';');
		getline(ss, category, ';');
		getline(ss, sport, ';');
		team.team = t;
		team.coach = coach;
		team.season = season;
		team.category = category;
		team.sport = sport;
	}
	file.close();
	return true;
}

void configuration() {
	cout << "-----------------" << endl;
	cout << "  CONFIGURATION  " << endl;
	cout << "-----------------" << endl << endl;
	cout  << "What's your name?" << endl;
	getline(cin, team.coach);
	cout << endl << "What's your team name?" << endl;
	getline(cin, team.team);
	cout << endl << "What season is it?(xxxx/xx)" << endl;
	getline(cin,team.season);
	cout << endl << "What category/league is your team in?" << endl;
	getline(cin, team.category);
	vector <string> s = { "Football","coming soon" };
	int a;
	while (true) {
		system("cls");
		a = menu(s, "SPORT");
		if (a == 2) {
			continue;
		}
		break;
	}
	switch (a) {
	case 1: {
		team.sport = "football";
	}
	}
	while (true) {
		system("cls");
		vector <string> y = { "Yes","No" };
		string g = "-----------\n   RECAP   \n-----------\n\nteam:            " + team.team + "\ncoach:           " + team.coach + "\nsport:           " + team.sport + "\nseason:          " + team.season + "\nCategory/league: " + team.category + "\n\nDo you want to change something?\n\n";
		int b = menuS(y, g);
		if (b == 2) {
			system("cls");
			saveConfiguration();
			return;
		}
		else if (b == 1) {
			vector <string> d = { team.team,team.coach,team.season,team.category,team.sport };
			int c = menu(d, "WHAT TO CHANGE?");
			switch (c) {
			case 1: {
				system("cls");
				cout << "insert the new team name" << endl;
				getline(cin, team.team);
				system("cls");
				break;
			}
			case 2: {
				system("cls");
				cout << "insert the new coach name" << endl;
				getline(cin, team.coach);
				system("cls");
				break;
			}
			case 3: {
				system("cls");
				cout << "insert the new season(xxxx/xx)" << endl;
				getline(cin, team.season);
				system("cls");
				break;
			}
			case  4: {
				system("cls");
				cout << "insert the new team category/league" << endl;
				getline(cin, team.category);
				system("cls");
				break;
			}
			case 5: {
				system("cls");
				int sp;
				while (true) {
					system("cls");
					sp = menu(s, "SPORT");
					if (sp == 2) {
						continue;
					}
					break;
				}
				if (sp == 1) {
					team.sport = "football";
				}
				system("cls");
				break;
			}
			}
			saveConfiguration();
		}
	}
}