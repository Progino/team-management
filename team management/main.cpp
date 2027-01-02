#include "system.h"
#include "configuration.h"
#include "options.h"
#include "file.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
	loadPlayer();
	loadTraining();
	loadMatch();
	if (!loadConfiguration()) {
		configuration();
	}
	system("cls");
	vector <string> m = { "Roster management","Training and attendance","Matches and lineups","Analytics and reports","Export and share","Settings","Exit"};
	while (true) {
		int a = menu(m, "TEAM MANAGEMENT");
		switch (a) {
		case 1: {
			roster();
			break;
		}
		case 2: {
			train();
			break;
		}
		case 3: {
			matches();
			break;
		}
		case 4: {
			analytics();
			break;
		}
		case 5: {
			share();
			break;
		}
		case 6: {
			settings();
			break;
		}
		case 7: {
			system("cls");
			return 0;
		}
		}
	}
}